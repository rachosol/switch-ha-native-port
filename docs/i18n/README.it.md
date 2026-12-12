<div align="center">

<img src="../../assets/logo.png" alt="Logo di Switch HA Native" width="96">

# Switch HA Native

**Sysmodule nativo per Atmosphère che pubblica la telemetria della Nintendo Switch su Home Assistant tramite MQTT.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#compatibilità)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#autore-e-licenza)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <strong>Italiano</strong> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

---

## Funzionalità principali

- **Sysmodule nativo:** un modulo di sistema `boot2` di Stratosphere (program ID `00FF000053484102`) che si avvia con la console; nessun overlay o app homebrew deve restare aperto.
- **Discovery di Home Assistant:** la console compare come dispositivo *Nintendo Switch* tramite MQTT discovery, senza YAML lato Home Assistant.
- **Telemetria di gioco e batteria:** stato della console, gioco in esecuzione (Title ID e nome), livello della batteria, tensione, temperatura, salute, stato di carica e un contatore heartbeat.
- **Installer in un solo passaggio:** un NRO libnx che incorpora il sysmodule, lo installa o lo aggiorna e non sovrascrive mai un `config.ini` esistente.
- **Nomi dei giochi in Home Assistant:** i nomi vengono risolti da un elenco in Home Assistant, quindi aggiungerne o correggerne uno non richiede mai di estrarre la scheda SD.
- **Solo telemetria:** streaming, RTSP, overlay, token HTTP di Home Assistant, accensione/spegnimento remoto, notifiche, audio, luminosità e funzioni dei controller sono esclusi di proposito.

---

## Entità pubblicate

Tutte le entità appartengono a un unico dispositivo, *Nintendo Switch*. I topic di stato sono `switch_ha/<id>/<entity>`, dove `<id>` è il client ID MQTT con ogni carattere diverso da lettere e cifre sostituito da `_` (`switch_ha_native` per impostazione predefinita). I record di discovery e gli stati vengono pubblicati con retain, all'incirca ogni 30 secondi.

| Entità | Tipo | Unità | Note |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | `running` mentre è aperto un gioco o un'applicazione, altrimenti `home`. |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`. |
| Current Game ID (`current_game_id`) | `sensor` | — | Title ID esadecimale di 16 cifre, oppure `none`. |
| Current Game (`current_game_title`) | `sensor` | — | Nome preso da `switch/switch-ha-native/titles.txt` se il file esiste e contiene il gioco; altrimenti il Title ID; `none` quando nessun gioco è in esecuzione. |
| Battery Level (`battery`) | `sensor` | % | Classe di dispositivo `battery`. |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | Classe di dispositivo `voltage`. |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | Classe di dispositivo `temperature`, un decimale. |
| Battery Health (`battery_health`) | `sensor` | % | Percentuale di usura della batteria riportata dal servizio di alimentazione della console, un decimale. |
| Is Charging (`charging`) | `binary_sensor` | — | `ON` quando è collegato un caricatore, altrimenti `OFF`. |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | Contatore del ciclo di 5 secondi del sysmodule dall'avvio; se smette di aumentare, la console è spenta o offline. |

Home Assistant crea gli entity ID dai nomi del dispositivo e dell'entità, ad esempio `sensor.nintendo_switch_battery_level` o `binary_sensor.nintendo_switch_is_charging`. A ogni pubblicazione il sysmodule cancella anche i record di discovery conservati delle entità di build precedenti (luminosità, volume, controller, RTSP, pulsanti di riavvio/spegnimento, notifiche e simili), così scompaiono da Home Assistant.

---

## Installazione e requisiti

- Una Nintendo Switch con Atmosphère (vedi [Compatibilità](#compatibilità)) e Homebrew Menu.
- Accesso di rete dalla console a un broker MQTT, raggiungibile tramite indirizzo IPv4.
- Home Assistant con l'integrazione MQTT e un utente MQTT per la console.

### Download

Scarica `switch-ha-native.nro` dall'[ultima release](https://github.com/rachosol/switch-ha-native-port/releases/latest). La release contiene anche `titles.txt` (l'elenco ufficiale dei nomi dei giochi) e `SHA256SUMS.txt`; verifica l'NRO con quest'ultimo prima di copiarlo:

```sh
sha256sum -c SHA256SUMS.txt
```

Copia l'NRO in `switch/switch-ha-native/` sulla scheda SD e avvialo dall'Homebrew Menu. I testi a schermo sono in spagnolo: premi **A** per installare o aggiornare e **+** per uscire. Poi riavvia completamente la console.

### Cosa installa

| Percorso sulla scheda SD | Scopo |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | Il sysmodule, incorporato nell'installer. |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | Avvia il sysmodule all'accensione. |
| `switch/switch-ha-native/config.ini` | Impostazioni MQTT. Creato solo se manca; un file esistente non viene mai sovrascritto. |

L'installer rimuove anche un vecchio `boot2.flag` dalla radice della cartella dei contenuti. Se esiste una configurazione nella precedente cartella `switch/switch-ha/`, viene copiata in `switch/switch-ha-native/config.ini` e la vecchia cartella viene eliminata. Dall'installer 1.1.0 non viene creato alcun `titles.txt`: i nomi dei giochi vengono risolti in Home Assistant (vedi [Nomi dei giochi in Home Assistant](#nomi-dei-giochi-in-home-assistant)). Il sysmodule scrive un file di diagnostica, `switch/.switch-ha-native-status.ini`, ogni 5 secondi (codici di esito della connessione e di MQTT, nessuna credenziale).

### Configurazione della Switch

Un nuovo `switch/switch-ha-native/config.ini` è un modello vuoto:

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`, `mqtt_username` e `mqtt_password` sono obbligatori; il sysmodule non si connette finché uno di essi è vuoto.
- `mqtt_host` deve essere un indirizzo IPv4; i nomi host DNS non vengono risolti.
- `mqtt_port` vale `1883` per impostazione predefinita. La connessione è TCP in chiaro (senza TLS), quindi usa un broker su una rete locale affidabile.
- Client ID, nome utente e password insieme non devono superare 111 caratteri, perché il pacchetto di connessione usa una lunghezza di un solo byte.
- Chiavi facoltative: `mqtt_client_id` (predefinito `switch-ha-native`; definisce anche l'ID del dispositivo e dei topic) e `mqtt_topic_prefix` (il prefisso di discovery, predefinito `homeassistant`).
- Non c'è un broker integrato (rimosso nella 1.2.0): ogni installazione ha bisogno del proprio `mqtt_host`.

Non fare mai commit né condividere un `config.ini` con credenziali reali.

#### Aggiornamenti e `config.ini`

- Installare o aggiornare non modifica mai un valore di un `config.ini` esistente.
- Dall'installer 1.2.0, se manca una chiave obbligatoria (`mqtt_host`, `mqtt_username`, `mqtt_password`), l'installer la aggiunge **vuota** in fondo al file e la mostra a schermo. Compilala prima di riavviare la console: senza di essa non viene inviata alcuna telemetria.
- **Aggiornamento dalla 1.1.0 o precedenti:** le configurazioni migrate dalla vecchia struttura `switch/switch-ha/` potrebbero non avere la riga `mqtt_host`; i sysmodule precedenti usavano allora un indirizzo del broker scritto nel codice. Quel ripiego non esiste più, quindi verifica che il tuo `config.ini` contenga `mqtt_host=<IPv4 del tuo broker>` prima di installare la 1.2.0.
- Il file di stato `switch/.switch-ha-native-status.ini` riporta l'esito in `mqtt_config_result`:

| Valore | Significato |
| :---: | :--- |
| `0` | Configurazione completa |
| `-1` | `config.ini` non trovato |
| `-2` | `config.ini` vuoto, di 1 KiB o più, oppure illeggibile |
| `-3` | `mqtt_host` mancante o vuoto |
| `-4` | `mqtt_username` mancante o vuoto |
| `-5` | `mqtt_password` mancante o vuoto |

Qualsiasi modifica futura alle chiavi di `config.ini` sarà indicata nelle note di release e in questa sezione (vedi [docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini), in inglese).

### Configurare MQTT in Home Assistant

Home Assistant consiglia la sua app ufficiale **Mosquitto broker**.

1. In Home Assistant apri **Settings → Apps → App store**, cerca **Mosquitto broker**, installalo e avvialo.
2. Apri la scheda **Configuration** dell'app e aggiungi un login dedicato alla console, con una password lunga e unica:

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Salva e riavvia l'app Mosquitto broker. Non riutilizzare un account amministratore di Home Assistant.
3. In **Settings → Devices & services** aggiungi l'integrazione **MQTT** se non è già presente. Verifica che MQTT discovery sia abilitato con il prefisso `homeassistant`.
4. Individua l'indirizzo IPv4 locale dell'host del broker e completa la configurazione della Switch:

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Riavvia completamente la Switch. Il dispositivo *Nintendo Switch* dovrebbe comparire tramite MQTT discovery entro circa un minuto.

La [documentazione MQTT di Home Assistant](https://www.home-assistant.io/integrations/mqtt/) tratta l'installazione del broker, la configurazione dell'integrazione e i login aggiuntivi.

### Nomi dei giochi in Home Assistant

La console pubblica il Title ID del gioco in esecuzione (`current_game_id`) e Home Assistant risolve il nome:

1. **Elenco ufficiale:** copia [`home-assistant/titles.txt`](../../home-assistant/titles.txt) (circa 17.700 titoli, una riga `TitleID;Nome` ciascuno, UTF-8), allegato anche a ogni release, in `/config/nintendo_switch/titles.txt`.
2. **Catalogo personale:** homebrew, port e correzioni si modificano dalla [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) tenendo premuto il gioco; hanno la precedenza sull'elenco ufficiale.

Il package [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) del repository della card configura entrambi, più `sensor.nintendo_switch_current_game_name` per le automazioni.

Il sysmodule legge ancora `switch/switch-ha-native/titles.txt` se esiste (separatore `;` o `:`) per compilare *Current Game*. Gli installer precedenti alla 1.1.0 creavano quel file; può essere eliminato quando Home Assistant risolve i nomi.

---

## Compatibilità

| Componente | Versione testata |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

Altre versioni di Atmosphère, del firmware o di Home Assistant non sono state testate; usarle è a tuo rischio.

---

## Architettura e tecnologie

- **Sysmodule:** C++ su [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) (libstratosphere), in `sysmodule/`. Usa un heap fisso di 64 KiB, socket BSD su `bsd:s`, `pm:dmnt` per l'applicazione in esecuzione e `psm` per i dati della batteria, e legge `config.ini` dalla scheda SD.
- **Client MQTT:** un'implementazione minima di MQTT 3.1.1. Ogni 30 secondi apre una connessione TCP, invia `CONNECT` (clean session, nome utente e password, keep-alive di 30 s), attende il `CONNACK`, pubblica tutti i record di discovery e gli stati con retain a QoS 0 e chiude il socket. Non ci sono TLS, sottoscrizioni né topic di disponibilità.
- **Discovery di Home Assistant:** topic di configurazione `homeassistant/<component>/<id>/<entity>/config` (prefisso configurabile con `mqtt_topic_prefix`) e topic di stato `switch_ha/<id>/<entity>`.
- **Installer:** C su libnx, in `installer/`. Il `switch-ha-native.nsp` del sysmodule è incorporato con `.incbin` da `installer/romfs/` e scritto sulla scheda SD.
- **CI:** GitHub Actions ([`build-installer.yml`](../../.github/workflows/build-installer.yml)) compila il sysmodule (Atmosphere-libs fissato a `6cc765fc`) e l'installer nel container `devkitpro/devkita64` e carica NSP e NRO come artefatto.

---

## Compilare dai sorgenti

Requisiti: devkitPro con devkitA64 e libnx (`DEVKITPRO` impostato) e il sottomodulo [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) per il sysmodule.

```sh
git submodule update --init --recursive
make
```

`make` compila il sysmodule, copia il suo NSP in `installer/romfs/switch-ha-native.nsp`, compila l'installer e scrive `dist/switch-ha-native.nro`. Per usare un checkout esistente di Atmosphere-libs al posto del sottomodulo:

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

Sono disponibili anche `make sysmodule`, `make installer` e `make clean`.

GitHub Actions compila entrambi: il sysmodule contro Atmosphere-libs fissato a `6cc765fc` (Atmosphère 1.10.1) con una correzione di tipo libnx di una riga, poi l'installer che incorpora quel sysmodule; entrambi vengono caricati come artefatto. Le procedure di release e di documentazione sono in [docs/MAINTAINING.md](../MAINTAINING.md) (in inglese).

---

## Autore e licenza

Mantenuto da **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native è un port nativo ridotto ispirato a [Switch Assistant](https://github.com/ErSeraph/switch-assistant) di ErSeraph, distribuito con licenza MIT. Conserva solo la telemetria MQTT nativa di Stratosphere.

Rilasciato con licenza MIT: vedi [LICENSE](../../LICENSE) e [NOTICE.md](../../NOTICE.md).
