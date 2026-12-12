<div align="center">

<img src="../../assets/logo.png" alt="Switch HA Native のロゴ" width="96">

# Switch HA Native

**Nintendo Switch のテレメトリーを MQTT 経由で Home Assistant に送信する、Atmosphère 用ネイティブ sysmodule。**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#互換性)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#作者とライセンス)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <strong>日本語</strong> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

---

## 主な機能

- **ネイティブ sysmodule：** 本体と同時に起動する Stratosphere の `boot2` システムモジュール（program ID `00FF000053484102`）。オーバーレイや自作アプリを開いたままにする必要はありません。
- **Home Assistant ディスカバリー：** 本体は MQTT ディスカバリーによって *Nintendo Switch* デバイスとして表示され、Home Assistant 側で YAML を書く必要はありません。
- **ゲームとバッテリーのテレメトリー：** 本体の状態、起動中のゲーム（Title ID と名前）、バッテリー残量、電圧、温度、劣化度、充電状態、ハートビートカウンター。
- **ワンステップのインストーラー：** sysmodule を内蔵した libnx 製 NRO。インストールまたは更新を行い、既存の `config.ini` を上書きすることはありません。
- **Home Assistant でのゲーム名：** ゲーム名は Home Assistant 内のリストから解決されるため、追加や修正のたびに SD カードを取り出す必要はありません。
- **テレメトリーのみ：** ストリーミング、RTSP、オーバーレイ、Home Assistant の HTTP トークン、リモート電源操作、通知、音声、明るさ、コントローラー関連の機能は意図的に除外しています。

---

## 公開されるエンティティ

すべてのエンティティは 1 つのデバイス *Nintendo Switch* に属します。状態トピックは `switch_ha/<id>/<entity>` で、`<id>` は MQTT クライアント ID の英数字以外の文字をすべて `_` に置き換えたものです（デフォルトは `switch_ha_native`）。ディスカバリーレコードと状態は retain 付きで、およそ 30 秒ごとに公開されます。

| エンティティ | 種類 | 単位 | 備考 |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | ゲームまたはアプリが開いている間は `running`、それ以外は `home`。 |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`。 |
| Current Game ID (`current_game_id`) | `sensor` | — | 16 桁の 16 進数 Title ID、または `none`。 |
| Current Game (`current_game_title`) | `sensor` | — | `switch/switch-ha-native/titles.txt` が存在しそのゲームが記載されていればその名前、なければ Title ID、ゲームが起動していなければ `none`。 |
| Battery Level (`battery`) | `sensor` | % | デバイスクラス `battery`。 |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | デバイスクラス `voltage`。 |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | デバイスクラス `temperature`、小数点以下 1 桁。 |
| Battery Health (`battery_health`) | `sensor` | % | 本体の電源サービスが報告するバッテリー劣化率、小数点以下 1 桁。 |
| Is Charging (`charging`) | `binary_sensor` | — | 充電器が接続されているときは `ON`、それ以外は `OFF`。 |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | 起動以降の sysmodule の 5 秒ループのカウンター。増えなくなった場合、本体は電源オフまたはオフラインです。 |

Home Assistant はデバイス名とエンティティ名から entity ID を生成します（例：`sensor.nintendo_switch_battery_level`、`binary_sensor.nintendo_switch_is_charging`）。sysmodule は公開のたびに、以前のビルドのエンティティ（明るさ、音量、コントローラー、RTSP、再起動/シャットダウンボタン、通知など）の retain されたディスカバリーレコードも消去するため、それらは Home Assistant から消えます。

---

## インストールと要件

- Atmosphère（[互換性](#互換性)を参照）と Homebrew Menu が動作する Nintendo Switch。
- 本体から MQTT ブローカーへのネットワーク接続（ブローカーは IPv4 アドレスで到達可能であること）。
- MQTT 統合を導入した Home Assistant と、本体用の MQTT ユーザー。

### ダウンロード

[最新リリース](https://github.com/rachosol/switch-ha-native-port/releases/latest)から `switch-ha-native.nro` を入手します。リリースには `titles.txt`（公式のゲーム名リスト）と `SHA256SUMS.txt` も含まれています。コピーする前に、後者で NRO を検証してください。

```sh
sha256sum -c SHA256SUMS.txt
```

NRO を SD カードの `switch/switch-ha-native/` にコピーし、Homebrew Menu から起動します。画面の表示はスペイン語です。**A** でインストールまたは更新、**+** で終了します。その後、本体を完全に再起動してください。

### インストールされるもの

| SD カード上のパス | 用途 |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | インストーラーに内蔵された sysmodule 本体。 |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | 起動時に sysmodule を開始します。 |
| `switch/switch-ha-native/config.ini` | MQTT 設定。存在しない場合のみ作成され、既存のファイルは上書きされません。 |

インストーラーは、コンテンツフォルダー直下にある古い `boot2.flag` も削除します。以前の `switch/switch-ha/` フォルダーに設定がある場合は `switch/switch-ha-native/config.ini` にコピーされ、古いフォルダーは削除されます。インストーラー 1.1.0 以降は `titles.txt` を作成しません。ゲーム名は Home Assistant で解決されます（[Home Assistant でのゲーム名](#home-assistant-でのゲーム名)を参照）。sysmodule は 5 秒ごとに診断ファイル `switch/.switch-ha-native-status.ini` を書き込みます（接続と MQTT の結果コードのみで、認証情報は含みません）。

### Switch の設定

新しく作成された `switch/switch-ha-native/config.ini` は空のテンプレートです。

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`、`mqtt_username`、`mqtt_password` は必須です。いずれかが空の間、sysmodule は接続しません。
- `mqtt_host` は IPv4 アドレスでなければなりません。DNS ホスト名は解決されません。
- `mqtt_port` のデフォルトは `1883` です。接続は暗号化なしの TCP（TLS なし）なので、信頼できるローカルネットワーク上のブローカーを使用してください。
- 接続パケットは 1 バイトの長さフィールドを使うため、クライアント ID、ユーザー名、パスワードの合計は 111 文字以内にする必要があります。
- 任意のキー：`mqtt_client_id`（デフォルト `switch-ha-native`。デバイス ID とトピック ID も決まります）と `mqtt_topic_prefix`（ディスカバリーのプレフィックス、デフォルト `homeassistant`）。
- 組み込みブローカーはありません（1.2.0 で削除）。すべてのインストールで独自の `mqtt_host` が必要です。

実際の認証情報を含む `config.ini` を決してコミットしたり共有したりしないでください。

#### 更新と `config.ini`

- インストールや更新で既存の `config.ini` の値が変更されることはありません。
- インストーラー 1.2.0 以降、必須キー（`mqtt_host`、`mqtt_username`、`mqtt_password`）が欠けている場合、インストーラーはそれを**空の値**でファイル末尾に追加し、画面に表示します。本体を再起動する前に入力してください。入力しないとテレメトリーは送信されません。
- **1.1.0 以前からのアップグレード：** 古い `switch/switch-ha/` 構成から移行した設定には `mqtt_host` の行がない場合があり、以前の sysmodule はその場合コードに埋め込まれたブローカーアドレスを使っていました。このフォールバックは廃止されたため、1.2.0 をインストールする前に `config.ini` に `mqtt_host=<ブローカーの IPv4>` があることを確認してください。
- 状態ファイル `switch/.switch-ha-native-status.ini` は `mqtt_config_result` に結果を記録します。

| 値 | 意味 |
| :---: | :--- |
| `0` | 設定は完全 |
| `-1` | `config.ini` が見つからない |
| `-2` | `config.ini` が空、1 KiB 以上、または読み取り不可 |
| `-3` | `mqtt_host` がないか空 |
| `-4` | `mqtt_username` がないか空 |
| `-5` | `mqtt_password` がないか空 |

今後 `config.ini` のキーに変更がある場合は、リリースノートとこのセクションに記載します（[docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini) を参照、英語）。

### Home Assistant で MQTT を設定する

Home Assistant は公式アプリ **Mosquitto broker** を推奨しています。

1. Home Assistant で **Settings → Apps → App store** を開き、**Mosquitto broker** を検索してインストールし、起動します。
2. アプリの **Configuration** タブを開き、長く一意なパスワードで本体専用のログインを追加します。

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   保存して Mosquitto broker アプリを再起動します。Home Assistant の管理者アカウントを使い回さないでください。
3. **Settings → Devices & services** で、まだなければ **MQTT** 統合を追加します。MQTT ディスカバリーがプレフィックス `homeassistant` で有効になっていることを確認します。
4. ブローカーが動作するホストのローカル IPv4 アドレスを調べ、Switch の設定に入力します。

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Switch を完全に再起動します。1 分ほどで *Nintendo Switch* デバイスが MQTT ディスカバリーによって表示されるはずです。

ブローカーのインストール、統合の設定、追加ログインについては [Home Assistant の MQTT ドキュメント](https://www.home-assistant.io/integrations/mqtt/)を参照してください。

### Home Assistant でのゲーム名

本体は起動中のゲームの Title ID（`current_game_id`）を公開し、Home Assistant が名前を解決します。

1. **公式リスト：** [`home-assistant/titles.txt`](../../home-assistant/titles.txt)（約 17,700 タイトル、1 行に 1 件の `TitleID;名前`、UTF-8。各リリースにも添付）を `/config/nintendo_switch/titles.txt` にコピーします。
2. **独自カタログ：** 自作ソフト、移植版、修正は [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) でゲームを長押しして編集します。公式リストより優先されます。

カードのリポジトリにある [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) パッケージで両方を設定でき、オートメーション用の `sensor.nintendo_switch_current_game_name` も用意されます。

sysmodule は、`switch/switch-ha-native/titles.txt` が存在すれば（区切り文字は `;` または `:`）引き続きそれを読み込んで *Current Game* を埋めます。1.1.0 より前のインストーラーはこのファイルを作成していました。Home Assistant で名前を解決できるようになれば削除してかまいません。

---

## 互換性

| コンポーネント | テスト済みバージョン |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

その他のバージョンの Atmosphère、ファームウェア、Home Assistant はテストしていません。使用は自己責任でお願いします。

---

## アーキテクチャと技術スタック

- **Sysmodule：** [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs)（libstratosphere）上の C++ で、`sysmodule/` にあります。64 KiB の固定ヒープ、`bsd:s` 上の BSD ソケット、起動中アプリの取得に `pm:dmnt`、バッテリー情報に `psm` を使い、SD カードから `config.ini` を読み込みます。
- **MQTT クライアント：** MQTT 3.1.1 の最小限の実装です。30 秒ごとに TCP 接続を開き、`CONNECT`（clean session、ユーザー名とパスワード、30 秒の keep-alive）を送信し、`CONNACK` を待ってから、すべてのディスカバリーレコードと状態を QoS 0 の retain で公開し、ソケットを閉じます。TLS、サブスクリプション、availability トピックはありません。
- **Home Assistant ディスカバリー：** 設定トピック `homeassistant/<component>/<id>/<entity>/config`（プレフィックスは `mqtt_topic_prefix` で変更可能）と状態トピック `switch_ha/<id>/<entity>`。
- **インストーラー：** libnx 上の C で、`installer/` にあります。sysmodule の `switch-ha-native.nsp` は `installer/romfs/` から `.incbin` で埋め込まれ、SD カードに書き込まれます。
- **CI：** GitHub Actions（[`build-installer.yml`](../../.github/workflows/build-installer.yml)）が `devkitpro/devkita64` コンテナ内で sysmodule（Atmosphere-libs は `6cc765fc` に固定）とインストーラーをビルドし、NSP と NRO をアーティファクトとしてアップロードします。

---

## ソースからビルドする

要件：devkitA64 と libnx を含む devkitPro（`DEVKITPRO` を設定済み）、および sysmodule 用の [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) サブモジュール。

```sh
git submodule update --init --recursive
make
```

`make` は sysmodule をビルドし、その NSP を `installer/romfs/switch-ha-native.nsp` にコピーし、インストーラーをビルドして `dist/switch-ha-native.nro` を出力します。サブモジュールの代わりに既存の Atmosphere-libs チェックアウトを使うには次のようにします。

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

`make sysmodule`、`make installer`、`make clean` も利用できます。

GitHub Actions は両方をビルドします。まず `6cc765fc`（Atmosphère 1.10.1）に固定した Atmosphere-libs に対し、libnx の型を 1 行修正したうえで sysmodule をビルドし、次にその sysmodule を埋め込んだインストーラーをビルドします。どちらもアーティファクトとしてアップロードされます。リリースとドキュメントの手順は [docs/MAINTAINING.md](../MAINTAINING.md)（英語）にあります。

---

## 作者とライセンス

メンテナー：**Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native は、ErSeraph による [Switch Assistant](https://github.com/ErSeraph/switch-assistant)（MIT ライセンスで配布）に着想を得た、機能を絞ったネイティブ移植版です。ネイティブの Stratosphere MQTT テレメトリーのみを残しています。

MIT ライセンスで公開しています。[LICENSE](../../LICENSE) と [NOTICE.md](../../NOTICE.md) を参照してください。
