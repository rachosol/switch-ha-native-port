<div align="center">

<img src="assets/logo.png" alt="Switch HA Native logo" width="96">

# Switch HA Native

**Native Atmosphère sysmodule that publishes Nintendo Switch telemetry to Home Assistant over MQTT.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#compatibility)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#author--license)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><strong>English</strong> · <a href="docs/i18n/README.es.md">Español</a> · <a href="docs/i18n/README.pt.md">Português</a> · <a href="docs/i18n/README.fr.md">Français</a> · <a href="docs/i18n/README.de.md">Deutsch</a> · <a href="docs/i18n/README.it.md">Italiano</a> · <a href="docs/i18n/README.zh-CN.md">简体中文</a> · <a href="docs/i18n/README.ja.md">日本語</a> · <a href="docs/i18n/README.ko.md">한국어</a> · <a href="docs/i18n/README.ru.md">Русский</a></p>

</div>

---

## Key Features

- **Native sysmodule:** a Stratosphere `boot2` system module (program ID `00FF000053484102`) that starts with the console; no overlay or homebrew app has to stay open.
- **Home Assistant discovery:** the console appears as a *Nintendo Switch* device through MQTT discovery, with no YAML on the Home Assistant side.
- **Game and battery telemetry:** console state, running game (Title ID and name), battery level, voltage, temperature, health, charging state and a heartbeat counter.
- **One-step installer:** a libnx NRO that embeds the sysmodule, installs or updates it, and never overwrites an existing `config.ini`.
- **Game names in Home Assistant:** names are resolved from a list in Home Assistant, so adding or correcting one never requires removing the SD card.
- **Telemetry only:** streaming, RTSP, overlay, Home Assistant HTTP token, remote power, notifications, audio, brightness and controller features are deliberately excluded.

---

## Published Entities

All entities belong to one device, *Nintendo Switch*. State topics are `switch_ha/<id>/<entity>`, where `<id>` is the MQTT client ID with every character other than letters and digits replaced by `_` (`switch_ha_native` by default). Discovery records and states are published retained, about every 30 seconds.

| Entity | Type | Unit | Notes |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | `running` while a game or application is open, otherwise `home`. |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`. |
| Current Game ID (`current_game_id`) | `sensor` | — | 16-digit hexadecimal Title ID, or `none`. |
| Current Game (`current_game_title`) | `sensor` | — | Name from `switch/switch-ha-native/titles.txt` if that file exists and lists the game; otherwise the Title ID; `none` when no game is running. |
| Battery Level (`battery`) | `sensor` | % | Device class `battery`. |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | Device class `voltage`. |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | Device class `temperature`, one decimal. |
| Battery Health (`battery_health`) | `sensor` | % | Battery age percentage reported by the console's power service, one decimal. |
| Is Charging (`charging`) | `binary_sensor` | — | `ON` when a charger is connected, `OFF` otherwise. |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | Counter of the sysmodule's 5-second loop since boot; if it stops increasing, the console is off or offline. |

Home Assistant builds entity IDs from the device and entity names, for example `sensor.nintendo_switch_battery_level` or `binary_sensor.nintendo_switch_is_charging`. On each publish the sysmodule also clears the retained discovery records of entities from earlier builds (brightness, volume, controllers, RTSP, reboot/shutdown buttons, notifications and similar), so they disappear from Home Assistant.

---

## Installation & Requirements

- A Nintendo Switch running Atmosphère (see [Compatibility](#compatibility)) with the Homebrew Menu.
- Network access from the console to an MQTT broker, reachable by IPv4 address.
- Home Assistant with the MQTT integration, and an MQTT user for the console.

### Download

Get `switch-ha-native.nro` from the [latest release](https://github.com/rachosol/switch-ha-native-port/releases/latest). The release also contains `titles.txt` (the official game-name list) and `SHA256SUMS.txt`; check the NRO against it before copying:

```sh
sha256sum -c SHA256SUMS.txt
```

Copy the NRO to `switch/switch-ha-native/` on the SD card and launch it from the Homebrew Menu. Its on-screen text is in Spanish: press **A** to install or update and **+** to exit. Restart the console completely afterwards.

### What it installs

| Path on the SD card | Purpose |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | The sysmodule, embedded in the installer. |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | Starts the sysmodule at boot. |
| `switch/switch-ha-native/config.ini` | MQTT settings. Created only if missing; an existing file is never overwritten. |

The installer also removes an older `boot2.flag` from the root of the content folder. If a configuration from the earlier `switch/switch-ha/` folder exists, it is copied to `switch/switch-ha-native/config.ini` and that old folder is deleted. Since installer 1.1.0 no `titles.txt` is created: game names are resolved in Home Assistant (see [Game names in Home Assistant](#game-names-in-home-assistant)). The sysmodule writes a diagnostic file, `switch/.switch-ha-native-status.ini`, every 5 seconds (connection and MQTT result codes, no credentials).

### Switch configuration

A new `switch/switch-ha-native/config.ini` is a blank template:

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`, `mqtt_username` and `mqtt_password` are required; the sysmodule does not connect while any of them is empty.
- `mqtt_host` must be an IPv4 address; DNS host names are not resolved.
- `mqtt_port` defaults to `1883`. The connection is plain TCP (no TLS), so use a broker on a trusted local network.
- Client ID, user name and password together must not exceed 111 characters, because the connect packet uses a single-byte length.
- Optional keys: `mqtt_client_id` (default `switch-ha-native`; it also sets the device and topic ID) and `mqtt_topic_prefix` (the discovery prefix, default `homeassistant`).
- There is no built-in broker (removed in 1.2.0): every installation needs its own `mqtt_host`.

Never commit or share a `config.ini` with real credentials.

#### Updates and `config.ini`

- Installing or updating never changes a value in an existing `config.ini`.
- Since installer 1.2.0, if a required key (`mqtt_host`, `mqtt_username`, `mqtt_password`) is missing, the installer appends it **empty** at the end of the file and lists it on screen. Fill it in before restarting the console: without it no telemetry is sent.
- **Upgrading from 1.1.0 or earlier:** configurations migrated from the old `switch/switch-ha/` layout may have no `mqtt_host` line; earlier sysmodules then used a broker address built into the code. That fallback is gone, so check that your `config.ini` has `mqtt_host=<your broker IPv4>` before installing 1.2.0.
- The status file `switch/.switch-ha-native-status.ini` reports the result in `mqtt_config_result`:

| Value | Meaning |
| :---: | :--- |
| `0` | Configuration complete |
| `-1` | `config.ini` not found |
| `-2` | `config.ini` empty, 1 KiB or larger, or unreadable |
| `-3` | `mqtt_host` missing or empty |
| `-4` | `mqtt_username` missing or empty |
| `-5` | `mqtt_password` missing or empty |

Any future change to the keys of `config.ini` is listed in the release notes and in this section (see [docs/MAINTAINING.md](docs/MAINTAINING.md#changes-that-affect-configini)).

### Set up MQTT in Home Assistant

Home Assistant recommends its official **Mosquitto broker** app.

1. In Home Assistant, open **Settings → Apps → App store**, search for **Mosquitto broker**, install it and start it.
2. Open the app's **Configuration** tab and add a dedicated login for the console, with a long, unique password:

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Save and restart the Mosquitto broker app. Do not reuse a Home Assistant administrator account.
3. In **Settings → Devices & services**, add the **MQTT** integration if it is not already present. Check that MQTT discovery is enabled with the prefix `homeassistant`.
4. Find the local IPv4 address of the broker host and fill in the Switch configuration:

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Restart the Switch completely. The *Nintendo Switch* device should appear through MQTT discovery within about a minute.

The [Home Assistant MQTT documentation](https://www.home-assistant.io/integrations/mqtt/) covers broker installation, integration setup and additional logins.

### Game names in Home Assistant

The console publishes the running game's Title ID (`current_game_id`) and Home Assistant resolves the name:

1. **Official list:** copy [`home-assistant/titles.txt`](home-assistant/titles.txt) (about 17,700 titles, one `TitleID;Name` line each, UTF-8), also attached to each release, to `/config/nintendo_switch/titles.txt`.
2. **Own catalog:** homebrew, ports and corrections are edited from the [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) by pressing and holding the game; they take priority over the official list.

The card repository's [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) package sets up both, plus `sensor.nintendo_switch_current_game_name` for automations.

The sysmodule still reads `switch/switch-ha-native/titles.txt` if it exists (`;` or `:` separator) to fill *Current Game*. Installers before 1.1.0 created that file; it can be deleted once Home Assistant resolves the names.

---

## Compatibility

| Component | Tested version |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

Other Atmosphère, firmware or Home Assistant versions have not been tested; using them is at your own risk.

---

## Architecture & Tech Stack

- **Sysmodule:** C++ on [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) (libstratosphere), in `sysmodule/`. It uses a fixed 64 KiB heap, BSD sockets on `bsd:s`, `pm:dmnt` for the running application and `psm` for battery data, and reads `config.ini` from the SD card.
- **MQTT client:** a minimal MQTT 3.1.1 implementation. Every 30 seconds it opens a TCP connection, sends `CONNECT` (clean session, user name and password, 30 s keep-alive), waits for `CONNACK`, publishes all discovery records and states retained at QoS 0, and closes the socket. There is no TLS, no subscription and no availability topic.
- **Home Assistant discovery:** configuration topics `homeassistant/<component>/<id>/<entity>/config` (prefix configurable with `mqtt_topic_prefix`) and state topics `switch_ha/<id>/<entity>`.
- **Installer:** C on libnx, in `installer/`. The sysmodule's `switch-ha-native.nsp` is embedded with `.incbin` from `installer/romfs/` and written to the SD card.
- **CI:** GitHub Actions ([`build-installer.yml`](.github/workflows/build-installer.yml)) builds the sysmodule (Atmosphere-libs pinned to `6cc765fc`) and the installer in the `devkitpro/devkita64` container and uploads the NSP and NRO as an artifact.

---

## Build from Source

Requirements: devkitPro with devkitA64 and libnx (`DEVKITPRO` set), and the [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) submodule for the sysmodule.

```sh
git submodule update --init --recursive
make
```

`make` builds the sysmodule, copies its NSP to `installer/romfs/switch-ha-native.nsp`, builds the installer and writes `dist/switch-ha-native.nro`. Use an existing Atmosphere-libs checkout instead of the submodule with:

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

`make sysmodule`, `make installer` and `make clean` are also available.

GitHub Actions builds both: the sysmodule against Atmosphere-libs pinned to `6cc765fc` (Atmosphère 1.10.1) with a one-line libnx type fix, then the installer embedding that sysmodule; both are uploaded as an artifact. Release and documentation procedures are in [docs/MAINTAINING.md](docs/MAINTAINING.md).

---

## Author & License

Maintained by **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native is a reduced native port inspired by [Switch Assistant](https://github.com/ErSeraph/switch-assistant) by ErSeraph, distributed under the MIT License. It keeps only the native Stratosphere MQTT telemetry.

Released under the MIT License: see [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md).
