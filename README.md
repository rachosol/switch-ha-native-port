# Switch HA Native

[![Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?label=release)](https://github.com/rachosol/switch-ha-native-port/releases/latest)
[![Build installer](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml/badge.svg)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)
[![License](https://img.shields.io/github/license/rachosol/switch-ha-native-port)](LICENSE)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue)](#compatibility)
[![Firmware](https://img.shields.io/badge/firmware-21.1.0-red)](#compatibility)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?logo=homeassistant&logoColor=white)](#set-up-mqtt-in-home-assistant)

**English** · [Español](#español)

## English

Native Stratosphere MQTT telemetry for Nintendo Switch and Home Assistant.

Maintained by [rachosol](https://github.com/rachosol). This is a focused port
based on the ideas and assets of [ErSeraph's Switch Assistant](https://github.com/ErSeraph/switch-assistant).
The upstream MIT license is included in [LICENSE](LICENSE), with attribution in
[NOTICE.md](NOTICE.md).

### Download

Get `switch-ha-native.nro` from the
[latest release](https://github.com/rachosol/switch-ha-native-port/releases/latest)
(SHA-256 checksums are attached), copy it to `switch/switch-ha-native/` on the
SD card and launch it from the Homebrew Menu. Pair it with the
[Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) for
the Home Assistant dashboard.

### What it installs

Launch `switch-ha-native.nro` from the Homebrew Menu. It installs the native
sysmodule at `atmosphere/contents/00FF000053484102/exefs.nsp`, creates the
required `flags/boot2.flag`, and uses `switch/switch-ha-native/` for the NRO
and `config.ini`. An existing configuration is never overwritten. Since
installer 1.1.0 it no longer creates a `titles.txt`: game names are resolved in
Home Assistant (see below). Restart the console completely after installation.

On first use, the installer creates a blank MQTT template and does not modify
an existing configuration. The sysmodule uses its built-in client ID and the
Home Assistant discovery prefix `homeassistant`.

Published telemetry: console/game state, game title and ID, battery level,
voltage, temperature, health, charging state, and heartbeat.

It intentionally contains no streaming, RTSP, overlay, Home Assistant HTTP
token, remote power controls, notifications, audio, brightness, or controller
features.

### Compatibility

This release was built and validated with **Atmosphère 1.10.1** (Horizon OS
21.1.0). No Atmosphère update is planned for the validated setup at this time.
Use on any other Atmosphère or Horizon OS version is untested and entirely at
the user's own discretion and risk.

### Build

Requirements: devkitA64, devkitPro/libnx, Docker (optional), and the
Atmosphere-libs submodule.

```sh
git submodule update --init --recursive
make
```

The GitHub-ready executable is written to `dist/switch-ha-native.nro`. GitHub
Actions (`.github/workflows/build-installer.yml`) rebuilds only the installer,
embedding the committed sysmodule `installer/romfs/switch-ha-native.nsp`, and
uploads the NRO as an artifact. To use the tested local Atmosphere-libs
checkout instead of the submodule:

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

### Releasing

Releases are cut by hand from a commit whose NRO was built by GitHub Actions,
so the published file is exactly the one tested on the console:

1. Bump `APP_VERSION` in `installer/Makefile` (and rebuild the sysmodule
   locally only if `sysmodule/` changed, committing the new
   `installer/romfs/switch-ha-native.nsp`).
2. Push the branch and wait for **Build installer** to pass. Download its
   `switch-ha-native-installer` artifact and copy the NRO to
   `dist/switch-ha-native.nro`; commit and push.
3. Test that NRO on a console (install, full restart, telemetry in Home
   Assistant) and note the firmware and Atmosphère versions.
4. Build the assets from the committed files (`git show` keeps
   `titles.txt` with LF line endings) and publish the release:

   ```sh
   v=1.1.0; mkdir -p rel
   git show HEAD:dist/switch-ha-native.nro > rel/switch-ha-native.nro
   git show HEAD:home-assistant/titles.txt > rel/titles.txt
   (cd rel && sha256sum switch-ha-native.nro titles.txt > SHA256SUMS.txt)
   gh release create "v$v" --target main --title "v$v" --notes-file notes.md \
     rel/switch-ha-native.nro rel/titles.txt rel/SHA256SUMS.txt
   ```

   The notes state what changed, the sysmodule and NRO SHA-256 prefixes, and
   the tested firmware/Atmosphère. Never attach a `config.ini` or credentials.
5. Download the published NRO and compare its SHA-256 with `dist/`.

### Updating this README

- **Languages.** The README is bilingual: **English first, Spanish second**,
  with the same sections in the same order, each starting with the language
  switcher (`**English** · [Español](#español)`). Change both in the same
  commit; the Spanish text is a translation, not a summary. Headings change the
  anchors used by the badges and switcher: update those links when renaming a
  heading. A new language gets its own section in the same order and an entry
  in both switchers.
- **Badges** (top of the file, in this order): latest release, *Build
  installer* workflow, license, tested Atmosphère, tested firmware and Home
  Assistant MQTT. Release, build and license update themselves; the
  Atmosphère and firmware badges are static and must match *Compatibility*
  (change them only after testing on a console). Use shields.io or GitHub
  workflow badges only, each linking to its source.
- Update it in the same commit as the change it describes: installer
  behaviour (*What it installs*), firmware/Atmosphère actually tested
  (*Compatibility*: only versions verified on a console), build or CI steps
  (*Build*, *Releasing*), files on the SD card, published entities, and the
  game-name flow with the Nintendo Switch Card.
- Mention version numbers only where they matter (for example "since
  installer 1.1.0") and link the latest release instead of hard-coding
  download URLs.
- Never include real hosts, usernames, passwords or tokens: use the
  placeholders already shown (`192.168.1.10`, `switch_ha`,
  `replace-with-a-long-unique-password`).
- Keep the attribution to the upstream project and the links to
  [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md).
- Before pushing, check that every relative link resolves (`home-assistant/`,
  `dist/`, workflow paths) and that code blocks still match the files.

### Switch configuration

The generated `switch/switch-ha-native/config.ini` is deliberately minimal:

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

Fill `mqtt_host`, `mqtt_username`, and `mqtt_password` yourself. `mqtt_port`
is configurable and defaults to 1883. The native network client accepts an
IPv4 address, not a DNS hostname. Do not commit real credentials. When this
installer migrates a legacy `switch-ha` configuration without `mqtt_host`, it
preserves the previous validated broker host for compatibility; newly created
templates never receive a host automatically.

### Game names live in Home Assistant

The console publishes the running game's 16-digit Title ID
(`current_game_id`); names are resolved in Home Assistant, so adding or
correcting one never requires removing the SD card:

1. **Official list:** copy [`home-assistant/titles.txt`](home-assistant/titles.txt)
   (about 17,700 titles, one `TitleID;Name` line each, UTF-8) to
   `/config/nintendo_switch/titles.txt`. Home Assistant looks the current
   Title ID up in it only when the game changes (a `shell_command` with `awk`).
2. **Own catalog** for homebrew, ports and corrections, edited from the
   [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card)
   by pressing and holding the game. It takes priority over the official list.

The card repository's
[`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml)
package sets up both and a `sensor.nintendo_switch_current_game_name` for
automations. The sysmodule still reads `switch/switch-ha-native/titles.txt` if
one is present (`;` or `:` separator) and otherwise publishes the Title ID as
the game name; installers before 1.1.0 created that file, and it can be
deleted once Home Assistant resolves the names.

### Set up MQTT in Home Assistant

Switch HA Native requires an MQTT broker reachable from the Switch. Home
Assistant recommends its official **Mosquitto broker** app.

1. In Home Assistant, open **Settings → Apps → App store**, search for
   **Mosquitto broker**, install it, and start it.
2. Open the app's **Configuration** tab and add a dedicated Switch login.
   Choose a long, unique password:

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Save the configuration and restart the Mosquitto broker app. Do not reuse a
   Home Assistant administrator account or commit this password to GitHub.
3. In **Settings → Devices & services**, add the **MQTT** integration if it is
   not already present. The setup wizard can configure the official broker
   automatically; verify that MQTT discovery is enabled and its prefix is
   `homeassistant`.
4. Find the local IPv4 address of Home Assistant or the broker host, then fill
   in the Switch template:

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Restart the Switch completely. The Nintendo Switch device should appear
   through MQTT discovery in roughly 30 seconds.

The official [Home Assistant MQTT documentation](https://www.home-assistant.io/integrations/mqtt/)
explains broker installation, integration setup, and additional logins.

---

## Español

[English](#english) · **Español**

Telemetría MQTT nativa de Stratosphere para Nintendo Switch y Home Assistant.

Mantenido por [rachosol](https://github.com/rachosol). Es un port enfocado,
basado en las ideas y los recursos de [Switch Assistant de ErSeraph](https://github.com/ErSeraph/switch-assistant).
La licencia MIT original se incluye en [LICENSE](LICENSE), con atribución en
[NOTICE.md](NOTICE.md).

### Descarga

Descarga `switch-ha-native.nro` del
[último release](https://github.com/rachosol/switch-ha-native-port/releases/latest)
(incluye las sumas SHA-256), cópialo a `switch/switch-ha-native/` en la SD e
inícialo desde Homebrew Menu. Para el panel de Home Assistant, úsalo junto con
la [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card).

### Qué instala

Inicia `switch-ha-native.nro` desde Homebrew Menu. Instala el sysmodule nativo
en `atmosphere/contents/00FF000053484102/exefs.nsp`, crea el `boot2.flag`
requerido en `flags/boot2.flag` y usa `switch/switch-ha-native/` para el NRO y
`config.ini`. Nunca sobrescribe una configuración existente. Desde el
instalador 1.1.0 ya no crea `titles.txt`: los nombres de los juegos se
resuelven en Home Assistant (ver abajo). Reinicia completamente la consola
después de instalar.

En el primer uso, el instalador crea una plantilla MQTT vacía y no modifica una
configuración existente. El sysmodule usa su client ID integrado y el prefijo
de discovery de Home Assistant `homeassistant`.

Telemetría publicada: estado de consola/juego, título e ID del juego, nivel de
batería, voltaje, temperatura, salud, estado de carga y heartbeat.

No incluye deliberadamente streaming, RTSP, overlay, token HTTP de Home
Assistant, controles remotos de energía, notificaciones, audio, brillo ni
funciones de mandos.

### Compatibilidad

Esta versión fue compilada y validada con **Atmosphère 1.10.1** (Horizon OS
21.1.0). Por el momento no se planea actualizar Atmosphère en la instalación
validada. El uso con cualquier otra versión de Atmosphère o de Horizon OS no
ha sido probado y queda completamente a discreción y riesgo de cada usuario.

### Compilación

Requisitos: devkitA64, devkitPro/libnx, Docker (opcional) y el submódulo
Atmosphere-libs.

```sh
git submodule update --init --recursive
make
```

El ejecutable listo para GitHub se genera en `dist/switch-ha-native.nro`.
GitHub Actions (`.github/workflows/build-installer.yml`) recompila solo el
instalador, con el sysmodule ya incluido en `installer/romfs/switch-ha-native.nsp`,
y publica el NRO como artefacto. Para usar la copia local verificada de
Atmosphere-libs en vez del submódulo:

```sh
make ATMOSPHERE_LIBS=/ruta/a/Atmosphere-libs
```

### Publicar un release

Los releases se crean a mano desde un commit cuyo NRO compiló GitHub Actions,
para que el archivo publicado sea exactamente el probado en la consola:

1. Sube `APP_VERSION` en `installer/Makefile` (recompila el sysmodule en local
   solo si cambió `sysmodule/` y haz commit del nuevo
   `installer/romfs/switch-ha-native.nsp`).
2. Haz push de la rama y espera a que **Build installer** pase. Descarga su
   artefacto `switch-ha-native-installer`, copia el NRO a
   `dist/switch-ha-native.nro`, haz commit y push.
3. Prueba ese NRO en una consola (instalar, reiniciar por completo, telemetría
   en Home Assistant) y anota las versiones de firmware y Atmosphère.
4. Genera los archivos desde lo que está en el commit (`git show` conserva
   `titles.txt` con saltos de línea LF) y publica el release con los comandos
   de la sección en inglés (`gh release create` con el NRO, `titles.txt` y
   `SHA256SUMS.txt`).
   Las notas indican qué cambió, los prefijos SHA-256 del sysmodule y del NRO,
   y el firmware/Atmosphère probados. Nunca adjuntes un `config.ini` ni
   credenciales.
5. Descarga el NRO publicado y compara su SHA-256 con el de `dist/`.

### Actualizar este README

- **Idiomas.** El README es bilingüe: **primero inglés, luego español**, con
  las mismas secciones en el mismo orden, cada una empezando por el selector de
  idioma (`[English](#english) · **Español**`). Cambia ambas en el mismo
  commit; el español es una traducción, no un resumen. Los títulos definen los
  anclajes que usan los badges y el selector: actualiza esos enlaces al
  renombrar un título. Un idioma nuevo lleva su propia sección en el mismo
  orden y una entrada en ambos selectores.
- **Badges** (arriba del archivo, en este orden): último release, workflow
  *Build installer*, licencia, Atmosphère probado, firmware probado y Home
  Assistant MQTT. Release, compilación y licencia se actualizan solos; los de
  Atmosphère y firmware son fijos y deben coincidir con *Compatibilidad*
  (cámbialos solo tras probar en una consola). Usa solo shields.io o badges de
  workflows de GitHub, cada uno enlazado a su origen.
- Actualízalo en el mismo commit que el cambio que describe: comportamiento
  del instalador (*Qué instala*), firmware/Atmosphère realmente probados
  (*Compatibilidad*: solo versiones verificadas en una consola), compilación o
  CI (*Compilación*, *Publicar un release*), archivos de la SD, entidades
  publicadas y el flujo de nombres de juegos con la Nintendo Switch Card.
- Menciona números de versión solo donde importan (por ejemplo "desde el
  instalador 1.1.0") y enlaza el último release en vez de fijar URLs de
  descarga.
- Nunca incluyas hosts, usuarios, contraseñas ni tokens reales: usa los
  marcadores que ya aparecen (`192.168.1.10`, `switch_ha`,
  `replace-with-a-long-unique-password`).
- Conserva la atribución al proyecto original y los enlaces a
  [LICENSE](LICENSE) y [NOTICE.md](NOTICE.md).
- Antes de hacer push, comprueba que todos los enlaces relativos funcionan
  (`home-assistant/`, `dist/`, rutas del workflow) y que los bloques de código
  coinciden con los archivos.

### Configuración de Switch

El archivo generado `switch/switch-ha-native/config.ini` se limita a lo necesario:

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

Completa tú mismo `mqtt_host`, `mqtt_username` y `mqtt_password`.
`mqtt_port` es configurable y su valor predeterminado es 1883. El cliente de
red nativo acepta una dirección IPv4, no un nombre DNS. No subas credenciales
reales al repositorio. Cuando este instalador migra una configuración antigua
de `switch-ha` sin `mqtt_host`, conserva el broker validado previamente por
compatibilidad; las plantillas creadas desde cero nunca reciben un host
automáticamente.

### Los nombres de los juegos viven en Home Assistant

La consola publica el Title ID de 16 dígitos del juego (`current_game_id`) y
Home Assistant resuelve el nombre, así que añadir o corregir uno nunca obliga a
sacar la SD:

1. **Lista oficial:** copia [`home-assistant/titles.txt`](home-assistant/titles.txt)
   (unos 17.700 títulos, una línea `TitleID;Nombre` en UTF-8) a
   `/config/nintendo_switch/titles.txt`. Home Assistant busca el Title ID solo
   cuando cambia el juego (un `shell_command` con `awk`).
2. **Catálogo propio** para homebrew, ports y correcciones, que se edita desde
   la [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card)
   manteniendo presionado el juego. Tiene prioridad sobre la lista oficial.

El paquete
[`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml)
del repositorio de la tarjeta configura ambos y un
`sensor.nintendo_switch_current_game_name` para automatizaciones. El sysmodule
todavía lee `switch/switch-ha-native/titles.txt` si existe (separador `;` o `:`)
y, si no, publica el Title ID como nombre; los instaladores anteriores a 1.1.0
creaban ese archivo, que se puede borrar cuando Home Assistant ya resuelve los
nombres.

### Configurar MQTT en Home Assistant

Switch HA Native necesita un broker MQTT accesible desde la Switch. Home
Assistant recomienda su aplicación oficial **Mosquitto broker**.

1. En Home Assistant, abre **Settings → Apps → App store**, busca
   **Mosquitto broker**, instálalo e inícialo.
2. Abre la pestaña **Configuration** de la aplicación y añade un login dedicado
   para la Switch. Elige una contraseña larga y única:

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Guarda la configuración y reinicia la aplicación Mosquitto broker. No
   reutilices una cuenta administradora de Home Assistant ni subas esta
   contraseña a GitHub.
3. En **Settings → Devices & services**, añade la integración **MQTT** si aún
   no existe. El asistente puede configurar automáticamente el broker oficial;
   verifica que MQTT discovery esté habilitado y que el prefijo sea
   `homeassistant`.
4. Obtén la IPv4 local de Home Assistant o del host del broker y completa la
   plantilla de Switch:

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Reinicia completamente la Switch. El dispositivo Nintendo Switch debería
   aparecer mediante MQTT discovery en unos 30 segundos.

La [documentación oficial de MQTT de Home Assistant](https://www.home-assistant.io/integrations/mqtt/)
explica la instalación del broker, la integración y los logins adicionales.
