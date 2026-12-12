<div align="center">

<img src="../../assets/logo.png" alt="Logo de Switch HA Native" width="96">

# Switch HA Native

**Sysmodule nativo de Atmosphère que publica la telemetría de la Nintendo Switch en Home Assistant por MQTT.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#compatibilidad)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#autor-y-licencia)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <strong>Español</strong> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

---

## Funciones principales

- **Sysmodule nativo:** un módulo de sistema `boot2` de Stratosphere (program ID `00FF000053484102`) que arranca con la consola; no hace falta mantener abierto ningún overlay ni aplicación homebrew.
- **Discovery de Home Assistant:** la consola aparece como dispositivo *Nintendo Switch* mediante MQTT discovery, sin YAML en Home Assistant.
- **Telemetría de juego y batería:** estado de la consola, juego en curso (Title ID y nombre), nivel de batería, voltaje, temperatura, salud, estado de carga y un contador heartbeat.
- **Instalador en un paso:** un NRO de libnx que incluye el sysmodule, lo instala o actualiza y nunca sobrescribe un `config.ini` existente.
- **Nombres de juegos en Home Assistant:** los nombres se resuelven con una lista en Home Assistant, así que añadir o corregir uno nunca obliga a sacar la SD.
- **Solo telemetría:** streaming, RTSP, overlay, token HTTP de Home Assistant, encendido/apagado remoto, notificaciones, audio, brillo y funciones de mandos quedan excluidos a propósito.

---

## Entidades publicadas

Todas las entidades pertenecen a un único dispositivo, *Nintendo Switch*. Los topics de estado son `switch_ha/<id>/<entity>`, donde `<id>` es el client ID de MQTT con todo carácter que no sea letra o dígito sustituido por `_` (`switch_ha_native` por defecto). Los registros de discovery y los estados se publican con retain, aproximadamente cada 30 segundos.

| Entidad | Tipo | Unidad | Notas |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | `running` mientras hay un juego o aplicación abierta; si no, `home`. |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`. |
| Current Game ID (`current_game_id`) | `sensor` | — | Title ID hexadecimal de 16 dígitos, o `none`. |
| Current Game (`current_game_title`) | `sensor` | — | Nombre tomado de `switch/switch-ha-native/titles.txt` si ese archivo existe e incluye el juego; si no, el Title ID; `none` cuando no hay juego en curso. |
| Battery Level (`battery`) | `sensor` | % | Clase de dispositivo `battery`. |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | Clase de dispositivo `voltage`. |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | Clase de dispositivo `temperature`, un decimal. |
| Battery Health (`battery_health`) | `sensor` | % | Porcentaje de desgaste de la batería que informa el servicio de energía de la consola, un decimal. |
| Is Charging (`charging`) | `binary_sensor` | — | `ON` cuando hay un cargador conectado; si no, `OFF`. |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | Contador del bucle de 5 segundos del sysmodule desde el arranque; si deja de aumentar, la consola está apagada o sin conexión. |

Home Assistant genera los entity ID a partir del nombre del dispositivo y de la entidad, por ejemplo `sensor.nintendo_switch_battery_level` o `binary_sensor.nintendo_switch_is_charging`. En cada publicación el sysmodule también borra los registros de discovery retenidos de entidades de versiones anteriores (brillo, volumen, mandos, RTSP, botones de reinicio/apagado, notificaciones y similares), para que desaparezcan de Home Assistant.

---

## Instalación y requisitos

- Una Nintendo Switch con Atmosphère (ver [Compatibilidad](#compatibilidad)) y Homebrew Menu.
- Acceso de red desde la consola a un broker MQTT, accesible por dirección IPv4.
- Home Assistant con la integración MQTT y un usuario MQTT para la consola.

### Descarga

Descarga `switch-ha-native.nro` del [último release](https://github.com/rachosol/switch-ha-native-port/releases/latest). El release también incluye `titles.txt` (la lista oficial de nombres de juegos) y `SHA256SUMS.txt`; comprueba el NRO con ese archivo antes de copiarlo:

```sh
sha256sum -c SHA256SUMS.txt
```

Copia el NRO a `switch/switch-ha-native/` en la SD e inícialo desde Homebrew Menu. Sus textos en pantalla están en español: pulsa **A** para instalar o actualizar y **+** para salir. Después reinicia la consola por completo.

### Qué instala

| Ruta en la SD | Función |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | El sysmodule, incluido en el instalador. |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | Hace que el sysmodule arranque con la consola. |
| `switch/switch-ha-native/config.ini` | Configuración MQTT. Solo se crea si no existe; un archivo existente nunca se sobrescribe. |

El instalador también borra un `boot2.flag` antiguo de la raíz de la carpeta de contenido. Si existe una configuración en la carpeta anterior `switch/switch-ha/`, se copia a `switch/switch-ha-native/config.ini` y esa carpeta antigua se elimina. Desde el instalador 1.1.0 no se crea ningún `titles.txt`: los nombres de los juegos se resuelven en Home Assistant (ver [Nombres de juegos en Home Assistant](#nombres-de-juegos-en-home-assistant)). El sysmodule escribe un archivo de diagnóstico, `switch/.switch-ha-native-status.ini`, cada 5 segundos (códigos de resultado de conexión y MQTT, sin credenciales).

### Configuración de la Switch

Un `switch/switch-ha-native/config.ini` nuevo es una plantilla vacía:

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`, `mqtt_username` y `mqtt_password` son obligatorios; el sysmodule no se conecta mientras alguno esté vacío.
- `mqtt_host` debe ser una dirección IPv4; los nombres DNS no se resuelven.
- `mqtt_port` vale `1883` por defecto. La conexión es TCP sin cifrar (sin TLS), así que usa un broker en una red local de confianza.
- El client ID, el usuario y la contraseña juntos no pueden superar 111 caracteres, porque el paquete de conexión usa una longitud de un solo byte.
- Claves opcionales: `mqtt_client_id` (por defecto `switch-ha-native`; también define el ID del dispositivo y de los topics) y `mqtt_topic_prefix` (el prefijo de discovery, por defecto `homeassistant`).
- No hay broker integrado (se quitó en la 1.2.0): cada instalación necesita su propio `mqtt_host`.

Nunca subas ni compartas un `config.ini` con credenciales reales.

#### Actualizaciones y `config.ini`

- Instalar o actualizar nunca cambia un valor de un `config.ini` existente.
- Desde el instalador 1.2.0, si falta una clave obligatoria (`mqtt_host`, `mqtt_username`, `mqtt_password`), el instalador la añade **vacía** al final del archivo y la muestra en pantalla. Complétala antes de reiniciar la consola: sin ella no se envía telemetría.
- **Si actualizas desde la 1.1.0 o anterior:** las configuraciones migradas del esquema antiguo `switch/switch-ha/` pueden no tener la línea `mqtt_host`; los sysmodules anteriores usaban entonces una dirección de broker escrita en el código. Esa alternativa ya no existe, así que comprueba que tu `config.ini` tenga `mqtt_host=<IPv4 de tu broker>` antes de instalar la 1.2.0.
- El archivo de estado `switch/.switch-ha-native-status.ini` informa el resultado en `mqtt_config_result`:

| Valor | Significado |
| :---: | :--- |
| `0` | Configuración completa |
| `-1` | No existe `config.ini` |
| `-2` | `config.ini` vacío, de 1 KiB o más, o ilegible |
| `-3` | Falta `mqtt_host` o está vacío |
| `-4` | Falta `mqtt_username` o está vacío |
| `-5` | Falta `mqtt_password` o está vacío |

Cualquier cambio futuro en las claves de `config.ini` se indica en las notas del release y en esta sección (ver [docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini), en inglés).

### Configurar MQTT en Home Assistant

Home Assistant recomienda su aplicación oficial **Mosquitto broker**.

1. En Home Assistant, abre **Settings → Apps → App store**, busca **Mosquitto broker**, instálalo e inícialo.
2. Abre la pestaña **Configuration** de la aplicación y añade un login dedicado para la consola, con una contraseña larga y única:

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Guarda y reinicia la aplicación Mosquitto broker. No reutilices una cuenta de administrador de Home Assistant.
3. En **Settings → Devices & services**, añade la integración **MQTT** si aún no existe. Comprueba que MQTT discovery esté habilitado con el prefijo `homeassistant`.
4. Obtén la dirección IPv4 local del host del broker y completa la configuración de la Switch:

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Reinicia la Switch por completo. El dispositivo *Nintendo Switch* debería aparecer mediante MQTT discovery en aproximadamente un minuto.

La [documentación de MQTT de Home Assistant](https://www.home-assistant.io/integrations/mqtt/) explica la instalación del broker, la configuración de la integración y los logins adicionales.

### Nombres de juegos en Home Assistant

La consola publica el Title ID del juego en curso (`current_game_id`) y Home Assistant resuelve el nombre:

1. **Lista oficial:** copia [`home-assistant/titles.txt`](../../home-assistant/titles.txt) (unos 17.700 títulos, una línea `TitleID;Nombre` por título, UTF-8), que también se adjunta a cada release, a `/config/nintendo_switch/titles.txt`.
2. **Catálogo propio:** homebrew, ports y correcciones se editan desde la [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) manteniendo presionado el juego; tienen prioridad sobre la lista oficial.

El paquete [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) del repositorio de la tarjeta configura ambos, además de `sensor.nintendo_switch_current_game_name` para automatizaciones.

El sysmodule todavía lee `switch/switch-ha-native/titles.txt` si existe (separador `;` o `:`) para rellenar *Current Game*. Los instaladores anteriores a 1.1.0 creaban ese archivo; se puede borrar cuando Home Assistant ya resuelve los nombres.

---

## Compatibilidad

| Componente | Versión probada |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

Otras versiones de Atmosphère, firmware o Home Assistant no se han probado; usarlas es bajo tu propio riesgo.

---

## Arquitectura y tecnologías

- **Sysmodule:** C++ sobre [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) (libstratosphere), en `sysmodule/`. Usa un heap fijo de 64 KiB, sockets BSD en `bsd:s`, `pm:dmnt` para la aplicación en curso y `psm` para los datos de batería, y lee `config.ini` de la SD.
- **Cliente MQTT:** una implementación mínima de MQTT 3.1.1. Cada 30 segundos abre una conexión TCP, envía `CONNECT` (clean session, usuario y contraseña, keep-alive de 30 s), espera el `CONNACK`, publica todos los registros de discovery y estados con retain y QoS 0, y cierra el socket. No hay TLS, ni suscripciones, ni topic de disponibilidad.
- **Discovery de Home Assistant:** topics de configuración `homeassistant/<component>/<id>/<entity>/config` (prefijo configurable con `mqtt_topic_prefix`) y topics de estado `switch_ha/<id>/<entity>`.
- **Instalador:** C sobre libnx, en `installer/`. El `switch-ha-native.nsp` del sysmodule se incluye con `.incbin` desde `installer/romfs/` y se escribe en la SD.
- **CI:** GitHub Actions ([`build-installer.yml`](../../.github/workflows/build-installer.yml)) compila el sysmodule (Atmosphere-libs fijado en `6cc765fc`) y el instalador en el contenedor `devkitpro/devkita64`, y sube el NSP y el NRO como artefacto.

---

## Compilar desde el código fuente

Requisitos: devkitPro con devkitA64 y libnx (`DEVKITPRO` definido) y el submódulo [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) para el sysmodule.

```sh
git submodule update --init --recursive
make
```

`make` compila el sysmodule, copia su NSP a `installer/romfs/switch-ha-native.nsp`, compila el instalador y escribe `dist/switch-ha-native.nro`. Para usar una copia existente de Atmosphere-libs en lugar del submódulo:

```sh
make ATMOSPHERE_LIBS=/ruta/a/Atmosphere-libs
```

También están disponibles `make sysmodule`, `make installer` y `make clean`.

GitHub Actions compila ambos: el sysmodule contra Atmosphere-libs fijado en `6cc765fc` (Atmosphère 1.10.1) con un arreglo de tipos de libnx de una línea, y luego el instalador con ese sysmodule dentro; los dos se suben como artefacto. Los procedimientos de release y de documentación están en [docs/MAINTAINING.md](../MAINTAINING.md) (en inglés).

---

## Autor y licencia

Mantenido por **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native es un port nativo reducido inspirado en [Switch Assistant](https://github.com/ErSeraph/switch-assistant) de ErSeraph, distribuido bajo la licencia MIT. Conserva solo la telemetría MQTT nativa de Stratosphere.

Publicado bajo la licencia MIT: ver [LICENSE](../../LICENSE) y [NOTICE.md](../../NOTICE.md).
