<div align="center">

<img src="../../assets/logo.png" alt="Логотип Switch HA Native" width="96">

# Switch HA Native

**Нативный sysmodule для Atmosphère, который публикует телеметрию Nintendo Switch в Home Assistant по MQTT.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#совместимость)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#автор-и-лицензия)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <strong>Русский</strong></p>

</div>

---

## Основные возможности

- **Нативный sysmodule:** системный модуль Stratosphere `boot2` (program ID `00FF000053484102`), который запускается вместе с консолью; не нужно держать открытыми оверлей или homebrew-приложение.
- **Обнаружение в Home Assistant:** консоль появляется как устройство *Nintendo Switch* через MQTT discovery, без YAML на стороне Home Assistant.
- **Телеметрия игры и батареи:** состояние консоли, запущенная игра (Title ID и название), уровень заряда, напряжение, температура, износ, состояние зарядки и счётчик heartbeat.
- **Установщик в один шаг:** NRO на libnx со встроенным sysmodule, который устанавливает или обновляет его и никогда не перезаписывает существующий `config.ini`.
- **Названия игр в Home Assistant:** названия определяются по списку в Home Assistant, поэтому для добавления или исправления названия никогда не нужно вынимать SD-карту.
- **Только телеметрия:** стриминг, RTSP, оверлей, HTTP-токен Home Assistant, удалённое включение/выключение, уведомления, звук, яркость и функции контроллеров намеренно исключены.

---

## Публикуемые сущности

Все сущности принадлежат одному устройству — *Nintendo Switch*. Топики состояния имеют вид `switch_ha/<id>/<entity>`, где `<id>` — это MQTT client ID, в котором каждый символ, кроме букв и цифр, заменён на `_` (по умолчанию `switch_ha_native`). Записи обнаружения и состояния публикуются с флагом retain примерно каждые 30 секунд.

| Сущность | Тип | Единица | Примечания |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | `running`, пока открыта игра или приложение, иначе `home`. |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`. |
| Current Game ID (`current_game_id`) | `sensor` | — | 16-значный шестнадцатеричный Title ID или `none`. |
| Current Game (`current_game_title`) | `sensor` | — | Название из `switch/switch-ha-native/titles.txt`, если файл существует и содержит игру; иначе Title ID; `none`, когда игра не запущена. |
| Battery Level (`battery`) | `sensor` | % | Класс устройства `battery`. |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | Класс устройства `voltage`. |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | Класс устройства `temperature`, один знак после запятой. |
| Battery Health (`battery_health`) | `sensor` | % | Процент износа батареи по данным службы питания консоли, один знак после запятой. |
| Is Charging (`charging`) | `binary_sensor` | — | `ON`, когда подключено зарядное устройство, иначе `OFF`. |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | Счётчик 5-секундного цикла sysmodule с момента загрузки; если он перестал расти, консоль выключена или не в сети. |

Home Assistant формирует entity ID из названий устройства и сущности, например `sensor.nintendo_switch_battery_level` или `binary_sensor.nintendo_switch_is_charging`. При каждой публикации sysmodule также очищает сохранённые записи обнаружения сущностей из прежних сборок (яркость, громкость, контроллеры, RTSP, кнопки перезагрузки/выключения, уведомления и т. п.), чтобы они исчезли из Home Assistant.

---

## Установка и требования

- Nintendo Switch с Atmosphère (см. [Совместимость](#совместимость)) и Homebrew Menu.
- Сетевой доступ с консоли к MQTT-брокеру, доступному по IPv4-адресу.
- Home Assistant с интеграцией MQTT и отдельный MQTT-пользователь для консоли.

### Загрузка

Скачайте `switch-ha-native.nro` из [последнего релиза](https://github.com/rachosol/switch-ha-native-port/releases/latest). В релизе также есть `titles.txt` (официальный список названий игр) и `SHA256SUMS.txt`; проверьте по нему NRO перед копированием:

```sh
sha256sum -c SHA256SUMS.txt
```

Скопируйте NRO в `switch/switch-ha-native/` на SD-карте и запустите его из Homebrew Menu. Текст на экране — на испанском: нажмите **A**, чтобы установить или обновить, и **+**, чтобы выйти. После этого полностью перезагрузите консоль.

### Что устанавливается

| Путь на SD-карте | Назначение |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | Сам sysmodule, встроенный в установщик. |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | Запускает sysmodule при загрузке. |
| `switch/switch-ha-native/config.ini` | Настройки MQTT. Создаётся, только если отсутствует; существующий файл никогда не перезаписывается. |

Установщик также удаляет старый `boot2.flag` из корня папки контента. Если в прежней папке `switch/switch-ha/` есть конфигурация, она копируется в `switch/switch-ha-native/config.ini`, а старая папка удаляется. Начиная с установщика 1.1.0 файл `titles.txt` не создаётся: названия игр определяются в Home Assistant (см. [Названия игр в Home Assistant](#названия-игр-в-home-assistant)). Каждые 5 секунд sysmodule записывает диагностический файл `switch/.switch-ha-native-status.ini` (коды результата подключения и MQTT, без учётных данных).

### Настройка Switch

Новый `switch/switch-ha-native/config.ini` — это пустой шаблон:

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`, `mqtt_username` и `mqtt_password` обязательны; пока хотя бы один из них пуст, sysmodule не подключается.
- `mqtt_host` должен быть IPv4-адресом; DNS-имена хостов не разрешаются.
- `mqtt_port` по умолчанию равен `1883`. Подключение идёт по обычному TCP (без TLS), поэтому используйте брокер в доверенной локальной сети.
- Client ID, имя пользователя и пароль вместе не должны превышать 111 символов, поскольку пакет подключения использует однобайтовую длину.
- Необязательные ключи: `mqtt_client_id` (по умолчанию `switch-ha-native`; также задаёт ID устройства и топиков) и `mqtt_topic_prefix` (префикс обнаружения, по умолчанию `homeassistant`).
- Встроенного брокера нет (удалён в 1.2.0): каждой установке нужен собственный `mqtt_host`.

Никогда не коммитьте и не публикуйте `config.ini` с настоящими учётными данными.

#### Обновления и `config.ini`

- Установка или обновление никогда не меняет значения в существующем `config.ini`.
- Начиная с установщика 1.2.0, если обязательный ключ (`mqtt_host`, `mqtt_username`, `mqtt_password`) отсутствует, установщик добавляет его **пустым** в конец файла и показывает на экране. Заполните его перед перезагрузкой консоли: без него телеметрия не отправляется.
- **Обновление с 1.1.0 или более ранней версии:** в конфигурациях, перенесённых из старой структуры `switch/switch-ha/`, может не быть строки `mqtt_host`; прежние sysmodule в этом случае использовали адрес брокера, зашитый в код. Этого запасного варианта больше нет, поэтому перед установкой 1.2.0 убедитесь, что в вашем `config.ini` есть `mqtt_host=<IPv4 вашего брокера>`.
- Файл состояния `switch/.switch-ha-native-status.ini` сообщает результат в `mqtt_config_result`:

| Значение | Смысл |
| :---: | :--- |
| `0` | Конфигурация полная |
| `-1` | `config.ini` не найден |
| `-2` | `config.ini` пуст, имеет размер 1 KiB или больше либо не читается |
| `-3` | `mqtt_host` отсутствует или пуст |
| `-4` | `mqtt_username` отсутствует или пуст |
| `-5` | `mqtt_password` отсутствует или пуст |

Любые будущие изменения ключей `config.ini` будут указаны в примечаниях к релизу и в этом разделе (см. [docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini), на английском).

### Настройка MQTT в Home Assistant

Home Assistant рекомендует своё официальное приложение **Mosquitto broker**.

1. В Home Assistant откройте **Settings → Apps → App store**, найдите **Mosquitto broker**, установите и запустите его.
2. Откройте вкладку **Configuration** приложения и добавьте отдельный логин для консоли с длинным уникальным паролем:

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Сохраните и перезапустите приложение Mosquitto broker. Не используйте повторно учётную запись администратора Home Assistant.
3. В **Settings → Devices & services** добавьте интеграцию **MQTT**, если её ещё нет. Убедитесь, что MQTT discovery включено с префиксом `homeassistant`.
4. Узнайте локальный IPv4-адрес хоста брокера и заполните конфигурацию Switch:

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Полностью перезагрузите Switch. Устройство *Nintendo Switch* должно появиться через MQTT discovery примерно в течение минуты.

В [документации MQTT для Home Assistant](https://www.home-assistant.io/integrations/mqtt/) описаны установка брокера, настройка интеграции и дополнительные логины.

### Названия игр в Home Assistant

Консоль публикует Title ID запущенной игры (`current_game_id`), а Home Assistant определяет её название:

1. **Официальный список:** скопируйте [`home-assistant/titles.txt`](../../home-assistant/titles.txt) (около 17 700 игр, по одной строке `TitleID;Название`, UTF-8), который также прикладывается к каждому релизу, в `/config/nintendo_switch/titles.txt`.
2. **Собственный каталог:** homebrew, порты и исправления редактируются в [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) долгим нажатием на игру; они имеют приоритет над официальным списком.

Пакет [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) из репозитория карточки настраивает и то и другое, а также `sensor.nintendo_switch_current_game_name` для автоматизаций.

Sysmodule по-прежнему читает `switch/switch-ha-native/titles.txt`, если он существует (разделитель `;` или `:`), чтобы заполнить *Current Game*. Установщики до 1.1.0 создавали этот файл; его можно удалить, как только Home Assistant начнёт определять названия.

---

## Совместимость

| Компонент | Проверенная версия |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

Другие версии Atmosphère, прошивки или Home Assistant не тестировались; используйте их на свой страх и риск.

---

## Архитектура и технологии

- **Sysmodule:** C++ на [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) (libstratosphere), в `sysmodule/`. Использует фиксированную кучу 64 KiB, BSD-сокеты через `bsd:s`, `pm:dmnt` для запущенного приложения и `psm` для данных батареи, а также читает `config.ini` с SD-карты.
- **MQTT-клиент:** минимальная реализация MQTT 3.1.1. Каждые 30 секунд он открывает TCP-соединение, отправляет `CONNECT` (clean session, имя пользователя и пароль, keep-alive 30 с), ждёт `CONNACK`, публикует все записи обнаружения и состояния с retain при QoS 0 и закрывает сокет. Нет ни TLS, ни подписок, ни топика доступности.
- **Обнаружение в Home Assistant:** топики конфигурации `homeassistant/<component>/<id>/<entity>/config` (префикс настраивается через `mqtt_topic_prefix`) и топики состояния `switch_ha/<id>/<entity>`.
- **Установщик:** C на libnx, в `installer/`. Файл `switch-ha-native.nsp` sysmodule встраивается через `.incbin` из `installer/romfs/` и записывается на SD-карту.
- **CI:** GitHub Actions ([`build-installer.yml`](../../.github/workflows/build-installer.yml)) собирает sysmodule (Atmosphere-libs зафиксирован на `6cc765fc`) и установщик в контейнере `devkitpro/devkita64` и загружает NSP и NRO как артефакт.

---

## Сборка из исходного кода

Требования: devkitPro с devkitA64 и libnx (задан `DEVKITPRO`) и подмодуль [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) для sysmodule.

```sh
git submodule update --init --recursive
make
```

`make` собирает sysmodule, копирует его NSP в `installer/romfs/switch-ha-native.nsp`, собирает установщик и записывает `dist/switch-ha-native.nro`. Чтобы использовать существующую копию Atmosphere-libs вместо подмодуля:

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

Также доступны `make sysmodule`, `make installer` и `make clean`.

GitHub Actions собирает оба компонента: сначала sysmodule против Atmosphere-libs, зафиксированного на `6cc765fc` (Atmosphère 1.10.1), с однострочным исправлением типа в libnx, затем установщик со встроенным sysmodule; оба загружаются как артефакт. Процедуры выпуска релизов и ведения документации описаны в [docs/MAINTAINING.md](../MAINTAINING.md) (на английском).

---

## Автор и лицензия

Сопровождает **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native — урезанный нативный порт, вдохновлённый [Switch Assistant](https://github.com/ErSeraph/switch-assistant) от ErSeraph, распространяемым по лицензии MIT. В нём оставлена только нативная MQTT-телеметрия Stratosphere.

Распространяется по лицензии MIT: см. [LICENSE](../../LICENSE) и [NOTICE.md](../../NOTICE.md).
