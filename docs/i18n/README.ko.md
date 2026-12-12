<div align="center">

<img src="../../assets/logo.png" alt="Switch HA Native 로고" width="96">

# Switch HA Native

**Nintendo Switch 텔레메트리를 MQTT로 Home Assistant에 게시하는 Atmosphère용 네이티브 sysmodule.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#호환성)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#작성자-및-라이선스)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <strong>한국어</strong> · <a href="README.ru.md">Русский</a></p>

</div>

---

## 주요 기능

- **네이티브 sysmodule:** 콘솔과 함께 시작되는 Stratosphere `boot2` 시스템 모듈(program ID `00FF000053484102`)입니다. 오버레이나 홈브루 앱을 계속 열어 둘 필요가 없습니다.
- **Home Assistant 디스커버리:** 콘솔이 MQTT 디스커버리를 통해 *Nintendo Switch* 기기로 나타나며, Home Assistant 쪽에서 YAML을 작성할 필요가 없습니다.
- **게임 및 배터리 텔레메트리:** 콘솔 상태, 실행 중인 게임(Title ID와 이름), 배터리 잔량, 전압, 온도, 수명, 충전 상태, 하트비트 카운터.
- **원스텝 설치 프로그램:** sysmodule을 내장한 libnx NRO로, 설치 또는 업데이트를 수행하며 기존 `config.ini`를 절대 덮어쓰지 않습니다.
- **Home Assistant의 게임 이름:** 이름은 Home Assistant의 목록에서 확인되므로, 이름을 추가하거나 수정할 때 SD 카드를 뺄 필요가 없습니다.
- **텔레메트리 전용:** 스트리밍, RTSP, 오버레이, Home Assistant HTTP 토큰, 원격 전원, 알림, 오디오, 밝기, 컨트롤러 기능은 의도적으로 제외했습니다.

---

## 게시되는 엔터티

모든 엔터티는 하나의 기기 *Nintendo Switch*에 속합니다. 상태 토픽은 `switch_ha/<id>/<entity>`이며, `<id>`는 MQTT 클라이언트 ID에서 영문자와 숫자 이외의 모든 문자를 `_`로 바꾼 값입니다(기본값 `switch_ha_native`). 디스커버리 레코드와 상태는 retain으로 약 30초마다 게시됩니다.

| 엔터티 | 유형 | 단위 | 비고 |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | 게임이나 애플리케이션이 열려 있으면 `running`, 그렇지 않으면 `home`. |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`. |
| Current Game ID (`current_game_id`) | `sensor` | — | 16자리 16진수 Title ID 또는 `none`. |
| Current Game (`current_game_title`) | `sensor` | — | `switch/switch-ha-native/titles.txt` 파일이 있고 해당 게임이 들어 있으면 그 이름, 없으면 Title ID, 실행 중인 게임이 없으면 `none`. |
| Battery Level (`battery`) | `sensor` | % | 기기 클래스 `battery`. |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | 기기 클래스 `voltage`. |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | 기기 클래스 `temperature`, 소수점 한 자리. |
| Battery Health (`battery_health`) | `sensor` | % | 콘솔 전원 서비스가 보고하는 배터리 노화 비율, 소수점 한 자리. |
| Is Charging (`charging`) | `binary_sensor` | — | 충전기가 연결되어 있으면 `ON`, 그렇지 않으면 `OFF`. |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | 부팅 이후 sysmodule 5초 루프의 카운터. 증가가 멈추면 콘솔이 꺼졌거나 오프라인 상태입니다. |

Home Assistant는 기기 이름과 엔터티 이름으로 entity ID를 만듭니다. 예: `sensor.nintendo_switch_battery_level`, `binary_sensor.nintendo_switch_is_charging`. 또한 sysmodule은 게시할 때마다 이전 빌드 엔터티(밝기, 볼륨, 컨트롤러, RTSP, 재시작/종료 버튼, 알림 등)의 retain된 디스커버리 레코드를 지워 Home Assistant에서 사라지게 합니다.

---

## 설치 및 요구 사항

- Atmosphère([호환성](#호환성) 참고)와 Homebrew Menu가 설치된 Nintendo Switch.
- 콘솔에서 IPv4 주소로 접근 가능한 MQTT 브로커로의 네트워크 연결.
- MQTT 통합이 설치된 Home Assistant와 콘솔용 MQTT 사용자.

### 다운로드

[최신 릴리스](https://github.com/rachosol/switch-ha-native-port/releases/latest)에서 `switch-ha-native.nro`를 받습니다. 릴리스에는 `titles.txt`(공식 게임 이름 목록)와 `SHA256SUMS.txt`도 들어 있습니다. 복사하기 전에 이 파일로 NRO를 검증하세요.

```sh
sha256sum -c SHA256SUMS.txt
```

NRO를 SD 카드의 `switch/switch-ha-native/`에 복사하고 Homebrew Menu에서 실행합니다. 화면 텍스트는 스페인어입니다. **A**를 눌러 설치 또는 업데이트하고 **+**를 눌러 종료합니다. 그런 다음 콘솔을 완전히 다시 시작하세요.

### 설치되는 항목

| SD 카드 경로 | 용도 |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | 설치 프로그램에 내장된 sysmodule. |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | 부팅 시 sysmodule을 시작합니다. |
| `switch/switch-ha-native/config.ini` | MQTT 설정. 없을 때만 생성되며, 기존 파일은 절대 덮어쓰지 않습니다. |

설치 프로그램은 콘텐츠 폴더 루트에 있는 예전 `boot2.flag`도 제거합니다. 이전 `switch/switch-ha/` 폴더에 설정이 있으면 `switch/switch-ha-native/config.ini`로 복사하고 예전 폴더는 삭제합니다. 설치 프로그램 1.1.0부터는 `titles.txt`를 만들지 않으며, 게임 이름은 Home Assistant에서 확인합니다([Home Assistant의 게임 이름](#home-assistant의-게임-이름) 참고). sysmodule은 5초마다 진단 파일 `switch/.switch-ha-native-status.ini`를 기록합니다(연결 및 MQTT 결과 코드만 있고 자격 증명은 없음).

### Switch 설정

새로 생성된 `switch/switch-ha-native/config.ini`는 빈 템플릿입니다.

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`, `mqtt_username`, `mqtt_password`는 필수입니다. 이 중 하나라도 비어 있으면 sysmodule은 연결하지 않습니다.
- `mqtt_host`는 IPv4 주소여야 하며, DNS 호스트 이름은 확인되지 않습니다.
- `mqtt_port`의 기본값은 `1883`입니다. 연결은 암호화되지 않은 TCP(TLS 없음)이므로 신뢰할 수 있는 로컬 네트워크의 브로커를 사용하세요.
- 연결 패킷이 1바이트 길이를 사용하므로 클라이언트 ID, 사용자 이름, 비밀번호를 합쳐 111자를 넘을 수 없습니다.
- 선택 키: `mqtt_client_id`(기본값 `switch-ha-native`, 기기 ID와 토픽 ID도 결정)와 `mqtt_topic_prefix`(디스커버리 접두사, 기본값 `homeassistant`).
- 내장 브로커는 없습니다(1.2.0에서 제거). 모든 설치에 자체 `mqtt_host`가 필요합니다.

실제 자격 증명이 들어 있는 `config.ini`를 절대 커밋하거나 공유하지 마세요.

#### 업데이트와 `config.ini`

- 설치나 업데이트는 기존 `config.ini`의 값을 절대 변경하지 않습니다.
- 설치 프로그램 1.2.0부터 필수 키(`mqtt_host`, `mqtt_username`, `mqtt_password`)가 없으면 설치 프로그램이 해당 키를 **빈 값**으로 파일 끝에 추가하고 화면에 표시합니다. 콘솔을 다시 시작하기 전에 값을 채우세요. 없으면 텔레메트리가 전송되지 않습니다.
- **1.1.0 이하에서 업그레이드하는 경우:** 예전 `switch/switch-ha/` 구조에서 마이그레이션된 설정에는 `mqtt_host` 줄이 없을 수 있으며, 이전 sysmodule은 이때 코드에 내장된 브로커 주소를 사용했습니다. 이 대체 동작은 없어졌으므로 1.2.0을 설치하기 전에 `config.ini`에 `mqtt_host=<브로커의 IPv4>`가 있는지 확인하세요.
- 상태 파일 `switch/.switch-ha-native-status.ini`는 `mqtt_config_result`에 결과를 기록합니다.

| 값 | 의미 |
| :---: | :--- |
| `0` | 설정 완료 |
| `-1` | `config.ini`를 찾을 수 없음 |
| `-2` | `config.ini`가 비어 있거나, 1 KiB 이상이거나, 읽을 수 없음 |
| `-3` | `mqtt_host`가 없거나 비어 있음 |
| `-4` | `mqtt_username`이 없거나 비어 있음 |
| `-5` | `mqtt_password`가 없거나 비어 있음 |

앞으로 `config.ini` 키가 바뀌면 릴리스 노트와 이 섹션에 기재됩니다([docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini) 참고, 영어).

### Home Assistant에서 MQTT 설정

Home Assistant는 공식 앱 **Mosquitto broker**를 권장합니다.

1. Home Assistant에서 **Settings → Apps → App store**를 열고 **Mosquitto broker**를 검색해 설치한 뒤 시작합니다.
2. 앱의 **Configuration** 탭을 열고 길고 고유한 비밀번호로 콘솔 전용 로그인을 추가합니다.

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   저장하고 Mosquitto broker 앱을 다시 시작합니다. Home Assistant 관리자 계정을 재사용하지 마세요.
3. **Settings → Devices & services**에서 **MQTT** 통합이 아직 없다면 추가합니다. MQTT 디스커버리가 접두사 `homeassistant`로 활성화되어 있는지 확인합니다.
4. 브로커 호스트의 로컬 IPv4 주소를 확인하고 Switch 설정을 채웁니다.

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Switch를 완전히 다시 시작합니다. 약 1분 안에 *Nintendo Switch* 기기가 MQTT 디스커버리를 통해 나타나야 합니다.

[Home Assistant MQTT 문서](https://www.home-assistant.io/integrations/mqtt/)에서 브로커 설치, 통합 설정, 추가 로그인을 다룹니다.

### Home Assistant의 게임 이름

콘솔은 실행 중인 게임의 Title ID(`current_game_id`)를 게시하고 Home Assistant가 이름을 확인합니다.

1. **공식 목록:** [`home-assistant/titles.txt`](../../home-assistant/titles.txt)(약 17,700개 타이틀, 한 줄에 `TitleID;이름` 하나, UTF-8, 각 릴리스에도 첨부됨)를 `/config/nintendo_switch/titles.txt`로 복사합니다.
2. **자체 카탈로그:** 홈브루, 포트, 수정 사항은 [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card)에서 게임을 길게 눌러 편집하며, 공식 목록보다 우선합니다.

카드 저장소의 [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) 패키지가 두 가지를 모두 설정하고, 자동화용 `sensor.nintendo_switch_current_game_name`도 추가합니다.

sysmodule은 `switch/switch-ha-native/titles.txt`가 있으면(구분자 `;` 또는 `:`) 여전히 이를 읽어 *Current Game*을 채웁니다. 1.1.0 이전 설치 프로그램이 이 파일을 만들었으며, Home Assistant에서 이름을 확인하게 되면 삭제해도 됩니다.

---

## 호환성

| 구성 요소 | 테스트한 버전 |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

다른 버전의 Atmosphère, 펌웨어, Home Assistant는 테스트하지 않았습니다. 사용에 따른 위험은 본인이 부담합니다.

---

## 아키텍처 및 기술 스택

- **Sysmodule:** [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs)(libstratosphere) 기반 C++이며 `sysmodule/`에 있습니다. 64 KiB 고정 힙, `bsd:s`의 BSD 소켓, 실행 중인 애플리케이션용 `pm:dmnt`, 배터리 데이터용 `psm`을 사용하고 SD 카드에서 `config.ini`를 읽습니다.
- **MQTT 클라이언트:** 최소한의 MQTT 3.1.1 구현입니다. 30초마다 TCP 연결을 열고 `CONNECT`(clean session, 사용자 이름과 비밀번호, 30초 keep-alive)를 보낸 뒤 `CONNACK`를 기다리고, 모든 디스커버리 레코드와 상태를 QoS 0 retain으로 게시한 다음 소켓을 닫습니다. TLS, 구독, availability 토픽은 없습니다.
- **Home Assistant 디스커버리:** 설정 토픽 `homeassistant/<component>/<id>/<entity>/config`(접두사는 `mqtt_topic_prefix`로 변경 가능)와 상태 토픽 `switch_ha/<id>/<entity>`.
- **설치 프로그램:** libnx 기반 C이며 `installer/`에 있습니다. sysmodule의 `switch-ha-native.nsp`는 `installer/romfs/`에서 `.incbin`으로 내장되어 SD 카드에 기록됩니다.
- **CI:** GitHub Actions([`build-installer.yml`](../../.github/workflows/build-installer.yml))가 `devkitpro/devkita64` 컨테이너에서 sysmodule(Atmosphere-libs는 `6cc765fc`로 고정)과 설치 프로그램을 빌드하고 NSP와 NRO를 아티팩트로 업로드합니다.

---

## 소스에서 빌드

요구 사항: devkitA64와 libnx가 포함된 devkitPro(`DEVKITPRO` 설정), 그리고 sysmodule용 [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) 서브모듈.

```sh
git submodule update --init --recursive
make
```

`make`는 sysmodule을 빌드하고, 그 NSP를 `installer/romfs/switch-ha-native.nsp`로 복사한 뒤, 설치 프로그램을 빌드하여 `dist/switch-ha-native.nro`를 생성합니다. 서브모듈 대신 기존 Atmosphere-libs 체크아웃을 사용하려면 다음과 같이 합니다.

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

`make sysmodule`, `make installer`, `make clean`도 사용할 수 있습니다.

GitHub Actions는 둘 다 빌드합니다. 먼저 `6cc765fc`(Atmosphère 1.10.1)로 고정한 Atmosphere-libs에 대해 libnx 타입을 한 줄 수정하여 sysmodule을 빌드하고, 이어서 그 sysmodule을 내장한 설치 프로그램을 빌드합니다. 둘 다 아티팩트로 업로드됩니다. 릴리스 및 문서 절차는 [docs/MAINTAINING.md](../MAINTAINING.md)(영어)에 있습니다.

---

## 작성자 및 라이선스

관리자: **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native는 ErSeraph의 [Switch Assistant](https://github.com/ErSeraph/switch-assistant)(MIT 라이선스로 배포)에서 영감을 받은 축소된 네이티브 포트입니다. 네이티브 Stratosphere MQTT 텔레메트리만 유지합니다.

MIT 라이선스로 배포됩니다. [LICENSE](../../LICENSE) 및 [NOTICE.md](../../NOTICE.md)를 참고하세요.
