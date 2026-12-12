<div align="center">

<img src="../../assets/logo.png" alt="Switch HA Native Logo" width="96">

# Switch HA Native

**Natives Atmosphère-Sysmodule, das Telemetrie der Nintendo Switch per MQTT an Home Assistant sendet.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#kompatibilität)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#autor-und-lizenz)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <strong>Deutsch</strong> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

---

## Hauptfunktionen

- **Natives Sysmodule:** ein Stratosphere-`boot2`-Systemmodul (Program-ID `00FF000053484102`), das mit der Konsole startet; kein Overlay und keine Homebrew-App muss geöffnet bleiben.
- **Home Assistant Discovery:** Die Konsole erscheint per MQTT Discovery als Gerät *Nintendo Switch*, ganz ohne YAML auf der Home-Assistant-Seite.
- **Spiel- und Akkutelemetrie:** Konsolenstatus, laufendes Spiel (Title ID und Name), Akkustand, Spannung, Temperatur, Zustand, Ladestatus und ein Heartbeat-Zähler.
- **Installation in einem Schritt:** ein libnx-NRO, das das Sysmodule enthält, es installiert oder aktualisiert und eine vorhandene `config.ini` nie überschreibt.
- **Spielnamen in Home Assistant:** Namen werden über eine Liste in Home Assistant aufgelöst, sodass man zum Hinzufügen oder Korrigieren nie die SD-Karte entnehmen muss.
- **Nur Telemetrie:** Streaming, RTSP, Overlay, HTTP-Token für Home Assistant, Fern-Ein-/Ausschalten, Benachrichtigungen, Audio, Helligkeit und Controller-Funktionen sind bewusst ausgeschlossen.

---

## Veröffentlichte Entitäten

Alle Entitäten gehören zu einem Gerät, *Nintendo Switch*. Die Status-Topics lauten `switch_ha/<id>/<entity>`, wobei `<id>` die MQTT-Client-ID ist, in der jedes Zeichen außer Buchstaben und Ziffern durch `_` ersetzt wird (standardmäßig `switch_ha_native`). Discovery-Einträge und Zustände werden mit Retain etwa alle 30 Sekunden veröffentlicht.

| Entität | Typ | Einheit | Hinweise |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | `running`, solange ein Spiel oder eine Anwendung geöffnet ist, sonst `home`. |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`. |
| Current Game ID (`current_game_id`) | `sensor` | — | 16-stellige hexadezimale Title ID oder `none`. |
| Current Game (`current_game_title`) | `sensor` | — | Name aus `switch/switch-ha-native/titles.txt`, falls die Datei existiert und das Spiel enthält; sonst die Title ID; `none`, wenn kein Spiel läuft. |
| Battery Level (`battery`) | `sensor` | % | Geräteklasse `battery`. |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | Geräteklasse `voltage`. |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | Geräteklasse `temperature`, eine Nachkommastelle. |
| Battery Health (`battery_health`) | `sensor` | % | Vom Energiedienst der Konsole gemeldeter Alterungsgrad des Akkus in Prozent, eine Nachkommastelle. |
| Is Charging (`charging`) | `binary_sensor` | — | `ON`, wenn ein Ladegerät angeschlossen ist, sonst `OFF`. |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | Zähler der 5-Sekunden-Schleife des Sysmodules seit dem Start; steigt er nicht mehr, ist die Konsole aus oder offline. |

Home Assistant bildet die Entity-IDs aus Geräte- und Entitätsnamen, zum Beispiel `sensor.nintendo_switch_battery_level` oder `binary_sensor.nintendo_switch_is_charging`. Bei jeder Veröffentlichung löscht das Sysmodule außerdem die gespeicherten Discovery-Einträge von Entitäten früherer Builds (Helligkeit, Lautstärke, Controller, RTSP, Neustart-/Ausschalt-Buttons, Benachrichtigungen und Ähnliches), damit sie aus Home Assistant verschwinden.

---

## Installation und Voraussetzungen

- Eine Nintendo Switch mit Atmosphère (siehe [Kompatibilität](#kompatibilität)) und dem Homebrew Menu.
- Netzwerkzugang von der Konsole zu einem MQTT-Broker, erreichbar über eine IPv4-Adresse.
- Home Assistant mit der MQTT-Integration und ein MQTT-Benutzer für die Konsole.

### Download

Lade `switch-ha-native.nro` aus dem [neuesten Release](https://github.com/rachosol/switch-ha-native-port/releases/latest) herunter. Das Release enthält außerdem `titles.txt` (die offizielle Liste der Spielnamen) und `SHA256SUMS.txt`; prüfe das NRO damit vor dem Kopieren:

```sh
sha256sum -c SHA256SUMS.txt
```

Kopiere das NRO nach `switch/switch-ha-native/` auf der SD-Karte und starte es aus dem Homebrew Menu. Die Bildschirmtexte sind auf Spanisch: Drücke **A** zum Installieren oder Aktualisieren und **+** zum Beenden. Starte die Konsole danach vollständig neu.

### Was installiert wird

| Pfad auf der SD-Karte | Zweck |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | Das Sysmodule, im Installer enthalten. |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | Startet das Sysmodule beim Booten. |
| `switch/switch-ha-native/config.ini` | MQTT-Einstellungen. Wird nur angelegt, wenn sie fehlt; eine vorhandene Datei wird nie überschrieben. |

Der Installer entfernt außerdem eine ältere `boot2.flag` aus dem Stammverzeichnis des Content-Ordners. Existiert eine Konfiguration im früheren Ordner `switch/switch-ha/`, wird sie nach `switch/switch-ha-native/config.ini` kopiert und der alte Ordner gelöscht. Seit Installer 1.1.0 wird keine `titles.txt` mehr angelegt: Spielnamen werden in Home Assistant aufgelöst (siehe [Spielnamen in Home Assistant](#spielnamen-in-home-assistant)). Das Sysmodule schreibt alle 5 Sekunden eine Diagnosedatei, `switch/.switch-ha-native-status.ini` (Ergebniscodes für Verbindung und MQTT, keine Zugangsdaten).

### Konfiguration der Switch

Eine neue `switch/switch-ha-native/config.ini` ist eine leere Vorlage:

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`, `mqtt_username` und `mqtt_password` sind Pflicht; solange einer davon leer ist, verbindet sich das Sysmodule nicht.
- `mqtt_host` muss eine IPv4-Adresse sein; DNS-Hostnamen werden nicht aufgelöst.
- `mqtt_port` ist standardmäßig `1883`. Die Verbindung läuft über unverschlüsseltes TCP (kein TLS), verwende daher einen Broker in einem vertrauenswürdigen lokalen Netz.
- Client-ID, Benutzername und Passwort dürfen zusammen höchstens 111 Zeichen lang sein, da das Connect-Paket eine Ein-Byte-Länge verwendet.
- Optionale Schlüssel: `mqtt_client_id` (Standard `switch-ha-native`; legt auch die Geräte- und Topic-ID fest) und `mqtt_topic_prefix` (das Discovery-Präfix, Standard `homeassistant`).
- Es gibt keinen eingebauten Broker (in 1.2.0 entfernt): Jede Installation braucht einen eigenen `mqtt_host`.

Committe oder teile niemals eine `config.ini` mit echten Zugangsdaten.

#### Updates und `config.ini`

- Installieren oder Aktualisieren ändert nie einen Wert in einer vorhandenen `config.ini`.
- Seit Installer 1.2.0 hängt der Installer einen fehlenden Pflichtschlüssel (`mqtt_host`, `mqtt_username`, `mqtt_password`) **leer** am Dateiende an und zeigt ihn auf dem Bildschirm an. Fülle ihn aus, bevor du die Konsole neu startest: Ohne ihn wird keine Telemetrie gesendet.
- **Update von 1.1.0 oder älter:** Aus dem alten Layout `switch/switch-ha/` migrierte Konfigurationen haben möglicherweise keine `mqtt_host`-Zeile; frühere Sysmodules nutzten dann eine im Code hinterlegte Broker-Adresse. Diesen Fallback gibt es nicht mehr; prüfe daher vor der Installation von 1.2.0, dass deine `config.ini` `mqtt_host=<IPv4 deines Brokers>` enthält.
- Die Statusdatei `switch/.switch-ha-native-status.ini` meldet das Ergebnis in `mqtt_config_result`:

| Wert | Bedeutung |
| :---: | :--- |
| `0` | Konfiguration vollständig |
| `-1` | `config.ini` nicht gefunden |
| `-2` | `config.ini` leer, 1 KiB oder größer oder nicht lesbar |
| `-3` | `mqtt_host` fehlt oder ist leer |
| `-4` | `mqtt_username` fehlt oder ist leer |
| `-5` | `mqtt_password` fehlt oder ist leer |

Jede künftige Änderung an den Schlüsseln der `config.ini` wird in den Release Notes und in diesem Abschnitt aufgeführt (siehe [docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini), auf Englisch).

### MQTT in Home Assistant einrichten

Home Assistant empfiehlt seine offizielle App **Mosquitto broker**.

1. Öffne in Home Assistant **Settings → Apps → App store**, suche nach **Mosquitto broker**, installiere und starte es.
2. Öffne den Tab **Configuration** der App und lege ein eigenes Login für die Konsole mit einem langen, einmaligen Passwort an:

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Speichere und starte die App Mosquitto broker neu. Verwende kein Administratorkonto von Home Assistant wieder.
3. Füge unter **Settings → Devices & services** die Integration **MQTT** hinzu, falls sie noch nicht vorhanden ist. Prüfe, dass MQTT Discovery mit dem Präfix `homeassistant` aktiviert ist.
4. Ermittle die lokale IPv4-Adresse des Broker-Hosts und ergänze die Konfiguration der Switch:

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Starte die Switch vollständig neu. Das Gerät *Nintendo Switch* sollte innerhalb von etwa einer Minute per MQTT Discovery erscheinen.

Die [MQTT-Dokumentation von Home Assistant](https://www.home-assistant.io/integrations/mqtt/) behandelt die Broker-Installation, die Einrichtung der Integration und zusätzliche Logins.

### Spielnamen in Home Assistant

Die Konsole veröffentlicht die Title ID des laufenden Spiels (`current_game_id`), und Home Assistant löst den Namen auf:

1. **Offizielle Liste:** Kopiere [`home-assistant/titles.txt`](../../home-assistant/titles.txt) (etwa 17.700 Titel, je eine Zeile `TitleID;Name`, UTF-8), die auch jedem Release beiliegt, nach `/config/nintendo_switch/titles.txt`.
2. **Eigener Katalog:** Homebrew, Ports und Korrekturen werden in der [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) durch langes Drücken auf das Spiel bearbeitet; sie haben Vorrang vor der offiziellen Liste.

Das Package [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) im Repository der Karte richtet beides ein, dazu `sensor.nintendo_switch_current_game_name` für Automatisierungen.

Das Sysmodule liest weiterhin `switch/switch-ha-native/titles.txt`, falls vorhanden (Trennzeichen `;` oder `:`), um *Current Game* zu befüllen. Installer vor 1.1.0 haben diese Datei angelegt; sie kann gelöscht werden, sobald Home Assistant die Namen auflöst.

---

## Kompatibilität

| Komponente | Getestete Version |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

Andere Versionen von Atmosphère, Firmware oder Home Assistant wurden nicht getestet; ihre Verwendung erfolgt auf eigenes Risiko.

---

## Architektur und Technologien

- **Sysmodule:** C++ auf [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) (libstratosphere), in `sysmodule/`. Es nutzt einen festen Heap von 64 KiB, BSD-Sockets über `bsd:s`, `pm:dmnt` für die laufende Anwendung und `psm` für Akkudaten und liest `config.ini` von der SD-Karte.
- **MQTT-Client:** eine minimale Implementierung von MQTT 3.1.1. Alle 30 Sekunden öffnet er eine TCP-Verbindung, sendet `CONNECT` (Clean Session, Benutzername und Passwort, 30 s Keep-Alive), wartet auf `CONNACK`, veröffentlicht alle Discovery-Einträge und Zustände mit Retain bei QoS 0 und schließt den Socket. Es gibt kein TLS, keine Subscription und kein Availability-Topic.
- **Home Assistant Discovery:** Konfigurations-Topics `homeassistant/<component>/<id>/<entity>/config` (Präfix über `mqtt_topic_prefix` konfigurierbar) und Status-Topics `switch_ha/<id>/<entity>`.
- **Installer:** C auf libnx, in `installer/`. Die `switch-ha-native.nsp` des Sysmodules wird per `.incbin` aus `installer/romfs/` eingebettet und auf die SD-Karte geschrieben.
- **CI:** GitHub Actions ([`build-installer.yml`](../../.github/workflows/build-installer.yml)) baut das Sysmodule (Atmosphere-libs fixiert auf `6cc765fc`) und den Installer im Container `devkitpro/devkita64` und lädt NSP und NRO als Artefakt hoch.

---

## Aus dem Quellcode bauen

Voraussetzungen: devkitPro mit devkitA64 und libnx (`DEVKITPRO` gesetzt) sowie das Submodul [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) für das Sysmodule.

```sh
git submodule update --init --recursive
make
```

`make` baut das Sysmodule, kopiert dessen NSP nach `installer/romfs/switch-ha-native.nsp`, baut den Installer und schreibt `dist/switch-ha-native.nro`. Um statt des Submoduls einen vorhandenen Atmosphere-libs-Checkout zu verwenden:

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

Außerdem stehen `make sysmodule`, `make installer` und `make clean` zur Verfügung.

GitHub Actions baut beides: das Sysmodule gegen Atmosphere-libs, fixiert auf `6cc765fc` (Atmosphère 1.10.1), mit einer einzeiligen libnx-Typkorrektur, danach den Installer mit diesem eingebetteten Sysmodule; beide werden als Artefakt hochgeladen. Release- und Dokumentationsabläufe stehen in [docs/MAINTAINING.md](../MAINTAINING.md) (auf Englisch).

---

## Autor und Lizenz

Gepflegt von **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native ist eine reduzierte native Portierung, inspiriert von [Switch Assistant](https://github.com/ErSeraph/switch-assistant) von ErSeraph, veröffentlicht unter der MIT-Lizenz. Sie behält nur die native MQTT-Telemetrie von Stratosphere.

Veröffentlicht unter der MIT-Lizenz: siehe [LICENSE](../../LICENSE) und [NOTICE.md](../../NOTICE.md).
