#include <switch.h>
#include <errno.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define CONTENTS_DIR "sdmc:/atmosphere/contents/00FF000053484102"
#define EXEFS_PATH CONTENTS_DIR "/exefs.nsp"
#define FLAGS_DIR CONTENTS_DIR "/flags"
#define BOOT_FLAG_PATH FLAGS_DIR "/boot2.flag"
#define LEGACY_BOOT_FLAG_PATH CONTENTS_DIR "/boot2.flag"
#define APP_DIR "sdmc:/switch/switch-ha-native"
#define CONFIG_PATH APP_DIR "/config.ini"
#define LEGACY_APP_DIR "sdmc:/switch/switch-ha"
#define LEGACY_CONFIG_PATH LEGACY_APP_DIR "/config.ini"

extern const unsigned char switch_ha_native_nsp_start[];
extern const unsigned char switch_ha_native_nsp_end[];

static bool ensure_dir(const char *path) {
    if (mkdir(path, 0777) == 0) return true;
    return errno == EEXIST;
}

static bool write_file(const char *path, const void *data, size_t size) {
    FILE *file = fopen(path, "wb");
    if (!file) return false;
    const size_t written = fwrite(data, 1, size, file);
    const int close_result = fclose(file);
    return written == size && close_result == 0;
}

static bool file_exists(const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) return false;
    fclose(file);
    return true;
}

static bool copy_file(const char *source_path, const char *destination_path) {
    FILE *source = fopen(source_path, "rb");
    if (!source) return false;
    FILE *destination = fopen(destination_path, "wb");
    if (!destination) { fclose(source); return false; }
    unsigned char buffer[4096];
    bool ok = true;
    size_t read;
    while ((read = fread(buffer, 1, sizeof(buffer), source)) != 0) {
        if (fwrite(buffer, 1, read, destination) != read) { ok = false; break; }
    }
    if (ferror(source)) ok = false;
    if (fclose(source) != 0) ok = false;
    if (fclose(destination) != 0) ok = false;
    return ok;
}

/* Keys the sysmodule requires (there is no built-in broker). Values are
 * never touched: a missing key is appended empty and reported so the user
 * completes it. Returns the number of keys added, or -1 on error. */
static const char *const REQUIRED_KEYS[] = { "mqtt_host", "mqtt_username", "mqtt_password" };

static bool has_key(const char *text, const char *key) {
    const size_t len = strlen(key);
    for (const char *line = text; line && *line; ) {
        while (*line == '\r' || *line == '\n' || *line == ' ' || *line == '\t') ++line;
        if (strncmp(line, key, len) == 0 && line[len] == '=') return true;
        line = strchr(line, '\n');
    }
    return false;
}

static int ensure_required_keys(void) {
    char text[1024] = {0};
    FILE *file = fopen(CONFIG_PATH, "rb");
    if (!file) return -1;
    const size_t size = fread(text, 1, sizeof(text) - 1, file);
    fclose(file);
    int added = 0;
    for (size_t i = 0; i < sizeof(REQUIRED_KEYS) / sizeof(REQUIRED_KEYS[0]); ++i) {
        if (has_key(text, REQUIRED_KEYS[i])) continue;
        file = fopen(CONFIG_PATH, "ab");
        if (!file) return -1;
        if (added == 0 && size > 0 && text[size - 1] != '\n') fputc('\n', file);
        fprintf(file, "%s=\n", REQUIRED_KEYS[i]);
        if (fclose(file) != 0) return -1;
        printf("config.ini: falta %s; se anadio vacia, completala.\n", REQUIRED_KEYS[i]);
        ++added;
    }
    return added;
}

static bool remove_tree(const char *path) {
    DIR *directory = opendir(path);
    if (!directory) return remove(path) == 0 || errno == ENOENT;
    struct dirent *entry;
    while ((entry = readdir(directory)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
        char child[512];
        snprintf(child, sizeof(child), "%s/%s", path, entry->d_name);
        struct stat status;
        if (stat(child, &status) == 0 && S_ISDIR(status.st_mode)) {
            if (!remove_tree(child)) { closedir(directory); return false; }
        } else if (remove(child) != 0 && errno != ENOENT) {
            closedir(directory);
            return false;
        }
    }
    closedir(directory);
    return rmdir(path) == 0 || errno == ENOENT;
}

static bool create_config(void) {
    static const char config[] =
        "# Switch HA Native MQTT configuration\n"
        "# Complete these values before restarting the console.\n"
        "mqtt_host=\n"
        "mqtt_port=1883\n"
        "mqtt_username=\n"
        "mqtt_password=\n";
    return write_file(CONFIG_PATH, config, sizeof(config) - 1);
}

int main(int argc, char *argv[]) {
    consoleInit(NULL);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);
    fsdevMountSdmc();

    printf("Switch HA Native\nMQTT telemetry installer\n\nA: instalar o actualizar\n+: salir\n");
    while (appletMainLoop()) {
        padUpdate(&pad);
        const u64 down = padGetButtonsDown(&pad);
        if (down & HidNpadButton_Plus) break;
        if (!(down & HidNpadButton_A)) {
            consoleUpdate(NULL);
            continue;
        }
        printf("\nInstalando...\n");
        const bool dirs = ensure_dir("sdmc:/atmosphere") && ensure_dir("sdmc:/atmosphere/contents") &&
                          ensure_dir(CONTENTS_DIR) && ensure_dir(FLAGS_DIR) && ensure_dir("sdmc:/switch") && ensure_dir(APP_DIR);
        const bool sysmodule = dirs && write_file(EXEFS_PATH, switch_ha_native_nsp_start,
            (size_t)(switch_ha_native_nsp_end - switch_ha_native_nsp_start));
        const bool boot_flag = sysmodule && write_file(BOOT_FLAG_PATH, "", 0);
        if (boot_flag) remove(LEGACY_BOOT_FLAG_PATH);
        /* Game names live in Home Assistant (home-assistant/ in the repository):
         * the installer no longer creates titles.txt. An existing one is left
         * untouched and the sysmodule still reads it if present. */
        if (boot_flag) printf("Nombres de juegos: en Home Assistant (titles.txt no se crea).\n");
        bool config = boot_flag;
        bool config_created = false;
        if (config) {
            FILE *existing = fopen(CONFIG_PATH, "rb");
            if (existing) { fclose(existing); printf("config.ini existente: conservado.\n"); }
            else if (file_exists(LEGACY_CONFIG_PATH)) { config = copy_file(LEGACY_CONFIG_PATH, CONFIG_PATH); }
            else { config = create_config(); config_created = config; }
        }
        int keys_added = 0;
        if (config && !config_created) {
            keys_added = ensure_required_keys();
            if (keys_added < 0) config = false;
        }
        const bool legacy_removed = config && remove_tree(LEGACY_APP_DIR);
        if (config && keys_added > 0 && legacy_removed) printf("\nCompleta switch/switch-ha-native/config.ini antes de reiniciar: sin esas claves no se envia telemetria.\n");
        else if (config && config_created && legacy_removed) printf("\nPlantilla creada en switch/switch-ha-native/config.ini. Completa MQTT antes de reiniciar.\n");
        else if (config && legacy_removed) printf("\nListo. Reinicia completamente la consola para activar el sysmodule.\n");
        else printf("\nError al instalar. Verifica la SD y vuelve a intentarlo.\n");
        printf("\nPulsa + para salir.\n");
        while (appletMainLoop()) { padUpdate(&pad); if (padGetButtonsDown(&pad) & HidNpadButton_Plus) goto done; consoleUpdate(NULL); }
    }
done:
    fsdevUnmountDevice("sdmc");
    consoleExit(NULL);
    return 0;
}
