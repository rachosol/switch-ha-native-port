# Maintaining Switch HA Native

Procedures for maintainers: cutting a release, keeping the README and its translations current, and what CI does.

## Releasing

Releases are cut by hand from a commit whose NRO was built by GitHub Actions, so the published file is exactly the one tested on a console.

1. **Bump the version.** Set `APP_VERSION` in `installer/Makefile`.
2. **Let CI build the sysmodule and the installer.** Push the branch and wait for **Build installer**. If the log shows the notice *Sysmodule differs from installer/romfs/switch-ha-native.nsp*, the sysmodule changed: download the `switch-ha-native-installer` artifact, copy its `romfs/switch-ha-native.nsp` to `installer/romfs/` and its NRO to `dist/switch-ha-native.nro`, then commit and push (the next run must report *Sysmodule matches the committed copy*).
3. **Check `config.ini` compatibility** (see [Changes that affect `config.ini`](#changes-that-affect-configini)) and say so in the release notes.
4. **Test on a console.** Install that NRO, restart the console completely and confirm the device and its entities update in Home Assistant. Write down the firmware, Atmosphère and Home Assistant versions used.
5. **Build the release assets from the commit.** Use `git show` rather than copying from the working tree: `home-assistant/titles.txt` is marked `-text` in `.gitattributes`, and `git show` keeps it byte-for-byte with LF line endings.

   ```sh
   v=1.2.0; mkdir -p rel
   git show HEAD:dist/switch-ha-native.nro > rel/switch-ha-native.nro
   git show HEAD:home-assistant/titles.txt > rel/titles.txt
   (cd rel && sha256sum switch-ha-native.nro titles.txt > SHA256SUMS.txt)
   gh release create "v$v" --target main --title "v$v" --notes-file notes.md \
     rel/switch-ha-native.nro rel/titles.txt rel/SHA256SUMS.txt
   ```

   The notes (`notes.md`, kept outside the repository) state what changed, the SHA-256 prefixes of the sysmodule NSP and the NRO, and the firmware/Atmosphère versions tested. Never attach a `config.ini` or any credentials.
6. **Verify the published files.** Download the release assets and check them against `SHA256SUMS.txt` and the committed NRO:

   ```sh
   gh release download "v$v" -D check
   (cd check && sha256sum -c SHA256SUMS.txt)
   sha256sum check/switch-ha-native.nro dist/switch-ha-native.nro
   ```

7. **Update the documentation** if the tested versions or behaviour changed (see below).

## Changes that affect `config.ini`

`config.ini` lives on the user's SD card and is never shipped, so every change to it must work for installations that already exist:

- **Never rename or repurpose a key** without a migration in the installer that keeps the old value.
- **Never overwrite a value.** The installer only creates a missing file from the template or appends missing required keys **empty** (`ensure_required_keys()` in `installer/source/main.c`, since 1.2.0). A new required key must be added to `REQUIRED_KEYS` there and to the template in `create_config()`.
- **No built-in defaults for site-specific values** (broker address, credentials). Defaults are allowed only for generic values (`mqtt_port=1883`, `mqtt_topic_prefix=homeassistant`, `mqtt_client_id=switch-ha-native`).
- **Report problems in the status file.** `LoadMqttCredentials()` returns a `ConfigResult` that is written as `mqtt_config_result`; a new failure reason gets a new negative code, documented in the README table in all languages.
- **Tell the user.** The release notes and the README section *Updates and `config.ini`* (all languages) list what changed, what the installer does automatically and what the user must fill in before restarting.
- **Test the upgrade path on a console:** with a complete `config.ini`, with one missing a required key, and with a legacy `switch/switch-ha/config.ini`.

History: 1.2.0 removed the broker address that earlier sysmodules used when a migrated `config.ini` had no `mqtt_host` line.

## Updating the README

### Languages

- `README.md` (English) is the source. Ten languages, like [HyperShield](https://github.com/rachosol/HyperShield): English, Spanish (`es`), Portuguese (`pt`), French (`fr`), German (`de`), Italian (`it`), Simplified Chinese (`zh-CN`), Japanese (`ja`), Korean (`ko`) and Russian (`ru`). Complete translations live in `docs/i18n/README.<code>.md`.
- **Icon:** every README (English and all translations) starts with the project icon centred above the title (`<img src="…" width="96">`). The icon is `assets/logo.png`.
- Release notes are written in the same ten languages: English first, then `## Español`, `## Português`, `## Français`, `## Deutsch`, `## Italiano`, `## 简体中文`, `## 日本語`, `## 한국어` and `## Русский`, separated by `---`.
- All ten files keep the same structure: same sections, order, tables and code blocks. Translations are full translations, not summaries. Code identifiers, file paths, YAML/INI keys, entity IDs and Home Assistant UI labels stay as they are.
- Update all ten in the same commit. The language switcher lists them in that order in every README, with the current one in `<strong>`.
- Anchor links (badges, the license link, cross-references) must match each file's own headings under GitHub's slug rules (lower case, spaces to `-`, punctuation such as `&` removed, accented letters kept). Renaming a heading means updating the links to it.
- Adding a language: create `docs/i18n/README.<code>.md` with the same structure and add an entry to the language switcher in **every** README, marking the current language with `<strong>`.

### Badges

In this order, at the top of every README, all with `?style=for-the-badge`:

| Badge | Kind | Links to |
|---|---|---|
| Platform: Nintendo Switch | static | nintendo.com |
| Atmosphère 1.10.1 | static, must match *Compatibility* | the Atmosphère release |
| Firmware 21.1.0 | static, must match *Compatibility* | the Compatibility section |
| Home Assistant MQTT | static | Home Assistant MQTT documentation |
| License MIT | static | the Author & License section |
| Latest Release | updates itself (`github/v/release`) | the repository's releases |
| Build | updates itself (`github/actions/workflow/status`) | the **Build installer** workflow |

Change the Atmosphère and firmware badges only after testing the new versions on a console, together with the *Compatibility* table. Use only shields.io or GitHub badges, each linked to its source.

### When to update

Update the README and both translations in the same commit as the change they describe:

- installer behaviour (*What it installs*, SD card paths, `config.ini` template);
- versions actually tested on a console (*Compatibility* and badges);
- build or CI steps (*Build from Source*, this file);
- published entities, topics or discovery behaviour (*Published Entities*, *Architecture & Tech Stack*);
- the game-name flow with the Nintendo Switch Card.

Mention version numbers only where they matter (for example "since installer 1.1.0") and link the latest release instead of hard-coding download URLs.

### Rules

- Never include real hosts, user names, passwords or tokens. Use the placeholders `192.168.1.10`, `switch_ha` and `replace-with-a-long-unique-password`.
- Keep the attribution to ErSeraph's [Switch Assistant](https://github.com/ErSeraph/switch-assistant) and the links to `LICENSE` and `NOTICE.md`.
- Before pushing, check every relative link and image from both the repository root and `docs/i18n/` (paths there start with `../../`), and that code blocks still match the files they describe.

### Screenshots

There are none yet. If added, put them in `docs/screenshots/`, reference them from all ten languages (`docs/screenshots/...` from the root, `../screenshots/...` from `docs/i18n/`) and add a *Screenshots* section after the header.

## Continuous integration

`.github/workflows/build-installer.yml` (**Build installer**) runs on pushes that touch `installer/**`, `sysmodule/**` or the workflow file, on pull requests, and manually (`workflow_dispatch`). In the `devkitpro/devkita64:latest` container it:

1. checks out the repository and clones Atmosphere-libs at `ATMOSPHERE_LIBS_REF` (`6cc765fc`, Atmosphère 1.10.1), applying the one-line `svcGetDebugEvent` type fix needed with current libnx;
2. builds the sysmodule, checks that `sysmodule/source/main.cpp` contains no IPv4 literal, compares the NSP with the committed `installer/romfs/switch-ha-native.nsp` (notice if it differs) and builds the installer embedding the fresh NSP;
3. checks that the installer no longer embeds a title database (`switch_ha_titles_txt` absent from `installer/source/resources.s`) and that the NRO is under 700,000 bytes;
4. prints the SHA-256 of the NRO and the embedded NSP;
5. uploads the NRO and the NSP as the `switch-ha-native-installer` artifact.

To support a newer Atmosphère, change `ATMOSPHERE_LIBS_REF` to the matching Atmosphere-libs commit, check whether the patch is still needed, and test on a console before updating the Compatibility table and badges.
