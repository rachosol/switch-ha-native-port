<div align="center">

<img src="../../assets/logo.png" alt="Switch HA Native 标志" width="96">

# Switch HA Native

**原生 Atmosphère 系统模块（sysmodule），通过 MQTT 将 Nintendo Switch 的遥测数据发布到 Home Assistant。**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#兼容性)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#作者与许可证)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <strong>简体中文</strong> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

---

## 主要功能

- **原生 sysmodule：** 一个 Stratosphere `boot2` 系统模块（program ID `00FF000053484102`），随主机启动；无需保持任何 overlay 或自制软件应用处于打开状态。
- **Home Assistant 自动发现：** 主机通过 MQTT discovery 以 *Nintendo Switch* 设备的形式出现，Home Assistant 端无需编写任何 YAML。
- **游戏与电池遥测：** 主机状态、正在运行的游戏（Title ID 与名称）、电池电量、电压、温度、健康度、充电状态以及一个心跳计数器。
- **一步式安装程序：** 一个 libnx NRO，内嵌 sysmodule，可安装或更新它，并且绝不会覆盖已有的 `config.ini`。
- **在 Home Assistant 中显示游戏名称：** 名称通过 Home Assistant 中的列表解析，因此添加或更正名称时无需取出 SD 卡。
- **仅限遥测：** 串流、RTSP、overlay、Home Assistant HTTP 令牌、远程开关机、通知、音频、亮度和手柄相关功能均被有意排除。

---

## 发布的实体

所有实体都属于同一个设备 *Nintendo Switch*。状态主题为 `switch_ha/<id>/<entity>`，其中 `<id>` 是 MQTT 客户端 ID，除字母和数字以外的所有字符都替换为 `_`（默认为 `switch_ha_native`）。发现记录和状态以 retain 方式发布，大约每 30 秒一次。

| 实体 | 类型 | 单位 | 说明 |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | 有游戏或应用打开时为 `running`，否则为 `home`。 |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`。 |
| Current Game ID (`current_game_id`) | `sensor` | — | 16 位十六进制 Title ID，或 `none`。 |
| Current Game (`current_game_title`) | `sensor` | — | 如果 `switch/switch-ha-native/titles.txt` 存在且包含该游戏，则取其中的名称；否则为 Title ID；没有游戏运行时为 `none`。 |
| Battery Level (`battery`) | `sensor` | % | 设备类别 `battery`。 |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | 设备类别 `voltage`。 |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | 设备类别 `temperature`，保留一位小数。 |
| Battery Health (`battery_health`) | `sensor` | % | 主机电源服务报告的电池老化百分比，保留一位小数。 |
| Is Charging (`charging`) | `binary_sensor` | — | 连接充电器时为 `ON`，否则为 `OFF`。 |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | sysmodule 自启动以来 5 秒循环的计数器；如果停止增长，说明主机已关机或离线。 |

Home Assistant 根据设备名和实体名生成 entity ID，例如 `sensor.nintendo_switch_battery_level` 或 `binary_sensor.nintendo_switch_is_charging`。每次发布时，sysmodule 还会清除早期版本实体的保留发现记录（亮度、音量、手柄、RTSP、重启/关机按钮、通知等），使它们从 Home Assistant 中消失。

---

## 安装与要求

- 一台运行 Atmosphère 的 Nintendo Switch（参见[兼容性](#兼容性)），并装有 Homebrew Menu。
- 主机能通过网络访问一个 MQTT broker，且该 broker 可通过 IPv4 地址访问。
- 安装了 MQTT 集成的 Home Assistant，以及一个供主机使用的 MQTT 用户。

### 下载

从[最新 release](https://github.com/rachosol/switch-ha-native-port/releases/latest) 下载 `switch-ha-native.nro`。release 中还包含 `titles.txt`（官方游戏名称列表）和 `SHA256SUMS.txt`；复制前请用后者校验 NRO：

```sh
sha256sum -c SHA256SUMS.txt
```

将 NRO 复制到 SD 卡上的 `switch/switch-ha-native/`，然后从 Homebrew Menu 启动。其屏幕文字为西班牙语：按 **A** 安装或更新，按 **+** 退出。完成后请完全重启主机。

### 安装内容

| SD 卡上的路径 | 用途 |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | sysmodule 本体，内嵌于安装程序中。 |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | 使 sysmodule 在开机时启动。 |
| `switch/switch-ha-native/config.ini` | MQTT 设置。仅在不存在时创建；已有文件绝不会被覆盖。 |

安装程序还会删除内容文件夹根目录中旧的 `boot2.flag`。如果旧文件夹 `switch/switch-ha/` 中存在配置，会将其复制到 `switch/switch-ha-native/config.ini` 并删除旧文件夹。自安装程序 1.1.0 起不再创建 `titles.txt`：游戏名称在 Home Assistant 中解析（参见[Home Assistant 中的游戏名称](#home-assistant-中的游戏名称)）。sysmodule 每 5 秒写入一个诊断文件 `switch/.switch-ha-native-status.ini`（连接与 MQTT 结果代码，不含凭据）。

### Switch 配置

新的 `switch/switch-ha-native/config.ini` 是一个空白模板：

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`、`mqtt_username` 和 `mqtt_password` 为必填项；只要其中任意一项为空，sysmodule 就不会连接。
- `mqtt_host` 必须是 IPv4 地址；不解析 DNS 主机名。
- `mqtt_port` 默认为 `1883`。连接为明文 TCP（无 TLS），因此请使用位于可信本地网络中的 broker。
- 客户端 ID、用户名和密码的总长度不得超过 111 个字符，因为连接报文使用单字节长度。
- 可选键：`mqtt_client_id`（默认 `switch-ha-native`；同时决定设备 ID 和主题 ID）和 `mqtt_topic_prefix`（发现前缀，默认 `homeassistant`）。
- 没有内置 broker（已在 1.2.0 中移除）：每次安装都需要设置自己的 `mqtt_host`。

切勿提交或分享包含真实凭据的 `config.ini`。

#### 更新与 `config.ini`

- 安装或更新绝不会修改已有 `config.ini` 中的任何值。
- 自安装程序 1.2.0 起，如果缺少必填键（`mqtt_host`、`mqtt_username`、`mqtt_password`），安装程序会在文件末尾追加该键且值为**空**，并在屏幕上列出。请在重启主机前填写：缺少它将不会发送任何遥测数据。
- **从 1.1.0 或更早版本升级：** 从旧的 `switch/switch-ha/` 结构迁移来的配置可能没有 `mqtt_host` 行；早期的 sysmodule 此时会使用写死在代码中的 broker 地址。该后备机制已移除，因此在安装 1.2.0 之前，请确认你的 `config.ini` 中有 `mqtt_host=<你的 broker 的 IPv4>`。
- 状态文件 `switch/.switch-ha-native-status.ini` 在 `mqtt_config_result` 中报告结果：

| 值 | 含义 |
| :---: | :--- |
| `0` | 配置完整 |
| `-1` | 未找到 `config.ini` |
| `-2` | `config.ini` 为空、大小达到或超过 1 KiB，或无法读取 |
| `-3` | `mqtt_host` 缺失或为空 |
| `-4` | `mqtt_username` 缺失或为空 |
| `-5` | `mqtt_password` 缺失或为空 |

今后对 `config.ini` 键的任何更改都会在 release 说明和本节中列出（参见 [docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini)，英文）。

### 在 Home Assistant 中设置 MQTT

Home Assistant 推荐使用其官方应用 **Mosquitto broker**。

1. 在 Home Assistant 中打开 **Settings → Apps → App store**，搜索 **Mosquitto broker**，安装并启动它。
2. 打开该应用的 **Configuration** 选项卡，为主机添加一个专用登录，并使用长且唯一的密码：

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   保存并重启 Mosquitto broker 应用。不要复用 Home Assistant 管理员账户。
3. 在 **Settings → Devices & services** 中，如果尚未添加 **MQTT** 集成，请添加它。确认已启用 MQTT discovery，且前缀为 `homeassistant`。
4. 查到 broker 所在主机的本地 IPv4 地址，并填写 Switch 配置：

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. 完全重启 Switch。*Nintendo Switch* 设备应在大约一分钟内通过 MQTT discovery 出现。

[Home Assistant MQTT 文档](https://www.home-assistant.io/integrations/mqtt/)介绍了 broker 安装、集成设置以及添加更多登录。

### Home Assistant 中的游戏名称

主机发布正在运行游戏的 Title ID（`current_game_id`），由 Home Assistant 解析名称：

1. **官方列表：** 将 [`home-assistant/titles.txt`](../../home-assistant/titles.txt)（约 17,700 个游戏，每行一条 `TitleID;名称`，UTF-8）复制到 `/config/nintendo_switch/titles.txt`；该文件也附在每个 release 中。
2. **自有目录：** 自制软件、移植版和更正内容可在 [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) 中长按游戏进行编辑；它们优先于官方列表。

卡片仓库中的 [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) 包会同时配置这两者，并提供用于自动化的 `sensor.nintendo_switch_current_game_name`。

如果存在 `switch/switch-ha-native/titles.txt`（分隔符为 `;` 或 `:`），sysmodule 仍会读取它来填充 *Current Game*。1.1.0 之前的安装程序会创建该文件；一旦 Home Assistant 能解析名称，即可删除它。

---

## 兼容性

| 组件 | 已测试版本 |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

其他版本的 Atmosphère、固件或 Home Assistant 未经测试；使用风险自负。

---

## 架构与技术栈

- **Sysmodule：** 基于 [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs)（libstratosphere）的 C++，位于 `sysmodule/`。它使用固定的 64 KiB 堆、`bsd:s` 上的 BSD 套接字、用于获取当前应用的 `pm:dmnt` 和用于电池数据的 `psm`，并从 SD 卡读取 `config.ini`。
- **MQTT 客户端：** 一个最小化的 MQTT 3.1.1 实现。每 30 秒打开一个 TCP 连接，发送 `CONNECT`（clean session、用户名和密码、30 秒 keep-alive），等待 `CONNACK`，以 QoS 0 和 retain 方式发布所有发现记录和状态，然后关闭套接字。没有 TLS、订阅或可用性（availability）主题。
- **Home Assistant 自动发现：** 配置主题 `homeassistant/<component>/<id>/<entity>/config`（前缀可通过 `mqtt_topic_prefix` 配置）和状态主题 `switch_ha/<id>/<entity>`。
- **安装程序：** 基于 libnx 的 C，位于 `installer/`。sysmodule 的 `switch-ha-native.nsp` 通过 `.incbin` 从 `installer/romfs/` 内嵌，并写入 SD 卡。
- **CI：** GitHub Actions（[`build-installer.yml`](../../.github/workflows/build-installer.yml)）在 `devkitpro/devkita64` 容器中构建 sysmodule（Atmosphere-libs 固定在 `6cc765fc`）和安装程序，并将 NSP 和 NRO 作为构件上传。

---

## 从源码构建

要求：带有 devkitA64 和 libnx 的 devkitPro（已设置 `DEVKITPRO`），以及供 sysmodule 使用的 [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) 子模块。

```sh
git submodule update --init --recursive
make
```

`make` 会构建 sysmodule，将其 NSP 复制到 `installer/romfs/switch-ha-native.nsp`，构建安装程序并写出 `dist/switch-ha-native.nro`。如需使用已有的 Atmosphere-libs 检出代替子模块：

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

另外还提供 `make sysmodule`、`make installer` 和 `make clean`。

GitHub Actions 会构建两者：先针对固定在 `6cc765fc`（Atmosphère 1.10.1）的 Atmosphere-libs 构建 sysmodule，并附带一行 libnx 类型修复，再构建内嵌该 sysmodule 的安装程序；两者都作为构件上传。发布与文档流程见 [docs/MAINTAINING.md](../MAINTAINING.md)（英文）。

---

## 作者与许可证

维护者：**Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native 是一个精简的原生移植版本，灵感来自 ErSeraph 的 [Switch Assistant](https://github.com/ErSeraph/switch-assistant)（以 MIT 许可证发布）。它只保留了原生的 Stratosphere MQTT 遥测功能。

以 MIT 许可证发布：参见 [LICENSE](../../LICENSE) 和 [NOTICE.md](../../NOTICE.md)。
