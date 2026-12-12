<div align="center">

<img src="../../assets/logo.png" alt="Logo do Switch HA Native" width="96">

# Switch HA Native

**Sysmodule nativo do Atmosphère que publica a telemetria do Nintendo Switch no Home Assistant via MQTT.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#compatibilidade)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#autor-e-licença)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <a href="README.es.md">Español</a> · <strong>Português</strong> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

---

## Principais recursos

- **Sysmodule nativo:** um módulo de sistema `boot2` do Stratosphere (program ID `00FF000053484102`) que inicia junto com o console; não é preciso manter aberto nenhum overlay nem app homebrew.
- **Discovery do Home Assistant:** o console aparece como dispositivo *Nintendo Switch* via MQTT discovery, sem YAML no Home Assistant.
- **Telemetria de jogo e bateria:** estado do console, jogo em execução (Title ID e nome), nível da bateria, tensão, temperatura, saúde, estado de carregamento e um contador heartbeat.
- **Instalador em um passo:** um NRO libnx que embute o sysmodule, instala ou atualiza e nunca sobrescreve um `config.ini` existente.
- **Nomes de jogos no Home Assistant:** os nomes são resolvidos a partir de uma lista no Home Assistant, então adicionar ou corrigir um nunca exige remover o cartão SD.
- **Apenas telemetria:** streaming, RTSP, overlay, token HTTP do Home Assistant, liga/desliga remoto, notificações, áudio, brilho e recursos de controles ficam de fora de propósito.

---

## Entidades publicadas

Todas as entidades pertencem a um único dispositivo, *Nintendo Switch*. Os tópicos de estado são `switch_ha/<id>/<entity>`, em que `<id>` é o client ID do MQTT com todo caractere que não seja letra ou dígito substituído por `_` (`switch_ha_native` por padrão). Os registros de discovery e os estados são publicados com retain, aproximadamente a cada 30 segundos.

| Entidade | Tipo | Unidade | Observações |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | `running` enquanto um jogo ou aplicativo está aberto; caso contrário, `home`. |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`. |
| Current Game ID (`current_game_id`) | `sensor` | — | Title ID hexadecimal de 16 dígitos, ou `none`. |
| Current Game (`current_game_title`) | `sensor` | — | Nome lido de `switch/switch-ha-native/titles.txt` se esse arquivo existir e listar o jogo; caso contrário, o Title ID; `none` quando nenhum jogo está em execução. |
| Battery Level (`battery`) | `sensor` | % | Classe de dispositivo `battery`. |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | Classe de dispositivo `voltage`. |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | Classe de dispositivo `temperature`, uma casa decimal. |
| Battery Health (`battery_health`) | `sensor` | % | Percentual de desgaste da bateria informado pelo serviço de energia do console, uma casa decimal. |
| Is Charging (`charging`) | `binary_sensor` | — | `ON` quando há um carregador conectado; caso contrário, `OFF`. |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | Contador do loop de 5 segundos do sysmodule desde a inicialização; se parar de aumentar, o console está desligado ou offline. |

O Home Assistant gera os entity IDs a partir dos nomes do dispositivo e da entidade, por exemplo `sensor.nintendo_switch_battery_level` ou `binary_sensor.nintendo_switch_is_charging`. A cada publicação o sysmodule também apaga os registros de discovery retidos de entidades de versões anteriores (brilho, volume, controles, RTSP, botões de reiniciar/desligar, notificações e similares), para que desapareçam do Home Assistant.

---

## Instalação e requisitos

- Um Nintendo Switch com Atmosphère (veja [Compatibilidade](#compatibilidade)) e Homebrew Menu.
- Acesso de rede do console a um broker MQTT, alcançável por endereço IPv4.
- Home Assistant com a integração MQTT e um usuário MQTT para o console.

### Download

Baixe `switch-ha-native.nro` do [release mais recente](https://github.com/rachosol/switch-ha-native-port/releases/latest). O release também traz `titles.txt` (a lista oficial de nomes de jogos) e `SHA256SUMS.txt`; confira o NRO com esse arquivo antes de copiá-lo:

```sh
sha256sum -c SHA256SUMS.txt
```

Copie o NRO para `switch/switch-ha-native/` no cartão SD e abra-o pelo Homebrew Menu. Os textos na tela estão em espanhol: pressione **A** para instalar ou atualizar e **+** para sair. Depois, reinicie o console por completo.

### O que é instalado

| Caminho no cartão SD | Função |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | O sysmodule, embutido no instalador. |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | Faz o sysmodule iniciar com o console. |
| `switch/switch-ha-native/config.ini` | Configuração MQTT. Criado apenas se não existir; um arquivo existente nunca é sobrescrito. |

O instalador também remove um `boot2.flag` antigo da raiz da pasta de conteúdo. Se existir uma configuração na pasta anterior `switch/switch-ha/`, ela é copiada para `switch/switch-ha-native/config.ini` e essa pasta antiga é excluída. Desde o instalador 1.1.0 nenhum `titles.txt` é criado: os nomes dos jogos são resolvidos no Home Assistant (veja [Nomes de jogos no Home Assistant](#nomes-de-jogos-no-home-assistant)). O sysmodule grava um arquivo de diagnóstico, `switch/.switch-ha-native-status.ini`, a cada 5 segundos (códigos de resultado da conexão e do MQTT, sem credenciais).

### Configuração do Switch

Um `switch/switch-ha-native/config.ini` novo é um modelo em branco:

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`, `mqtt_username` e `mqtt_password` são obrigatórios; o sysmodule não se conecta enquanto algum deles estiver vazio.
- `mqtt_host` deve ser um endereço IPv4; nomes DNS não são resolvidos.
- `mqtt_port` é `1883` por padrão. A conexão é TCP sem criptografia (sem TLS), então use um broker em uma rede local confiável.
- Client ID, usuário e senha juntos não podem passar de 111 caracteres, porque o pacote de conexão usa um comprimento de um único byte.
- Chaves opcionais: `mqtt_client_id` (padrão `switch-ha-native`; também define o ID do dispositivo e dos tópicos) e `mqtt_topic_prefix` (o prefixo de discovery, padrão `homeassistant`).
- Não há broker embutido (removido na 1.2.0): cada instalação precisa do seu próprio `mqtt_host`.

Nunca faça commit nem compartilhe um `config.ini` com credenciais reais.

#### Atualizações e `config.ini`

- Instalar ou atualizar nunca altera um valor de um `config.ini` existente.
- Desde o instalador 1.2.0, se faltar uma chave obrigatória (`mqtt_host`, `mqtt_username`, `mqtt_password`), o instalador a acrescenta **vazia** no fim do arquivo e a mostra na tela. Preencha-a antes de reiniciar o console: sem ela nenhuma telemetria é enviada.
- **Atualizando da 1.1.0 ou anterior:** configurações migradas do layout antigo `switch/switch-ha/` podem não ter a linha `mqtt_host`; os sysmodules anteriores usavam então um endereço de broker escrito no código. Essa alternativa não existe mais, então confira se o seu `config.ini` tem `mqtt_host=<IPv4 do seu broker>` antes de instalar a 1.2.0.
- O arquivo de status `switch/.switch-ha-native-status.ini` informa o resultado em `mqtt_config_result`:

| Valor | Significado |
| :---: | :--- |
| `0` | Configuração completa |
| `-1` | `config.ini` não encontrado |
| `-2` | `config.ini` vazio, com 1 KiB ou mais, ou ilegível |
| `-3` | `mqtt_host` ausente ou vazio |
| `-4` | `mqtt_username` ausente ou vazio |
| `-5` | `mqtt_password` ausente ou vazio |

Qualquer mudança futura nas chaves do `config.ini` é indicada nas notas do release e nesta seção (veja [docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini), em inglês).

### Configurar o MQTT no Home Assistant

O Home Assistant recomenda seu app oficial **Mosquitto broker**.

1. No Home Assistant, abra **Settings → Apps → App store**, procure **Mosquitto broker**, instale e inicie.
2. Abra a aba **Configuration** do app e adicione um login dedicado para o console, com uma senha longa e única:

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Salve e reinicie o app Mosquitto broker. Não reutilize uma conta de administrador do Home Assistant.
3. Em **Settings → Devices & services**, adicione a integração **MQTT** se ela ainda não existir. Verifique se o MQTT discovery está ativado com o prefixo `homeassistant`.
4. Descubra o endereço IPv4 local do host do broker e preencha a configuração do Switch:

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Reinicie o Switch por completo. O dispositivo *Nintendo Switch* deve aparecer via MQTT discovery em cerca de um minuto.

A [documentação de MQTT do Home Assistant](https://www.home-assistant.io/integrations/mqtt/) explica a instalação do broker, a configuração da integração e logins adicionais.

### Nomes de jogos no Home Assistant

O console publica o Title ID do jogo em execução (`current_game_id`) e o Home Assistant resolve o nome:

1. **Lista oficial:** copie [`home-assistant/titles.txt`](../../home-assistant/titles.txt) (cerca de 17.700 títulos, uma linha `TitleID;Nome` por título, UTF-8), também anexado a cada release, para `/config/nintendo_switch/titles.txt`.
2. **Catálogo próprio:** homebrew, ports e correções são editados pelo [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) mantendo o jogo pressionado; eles têm prioridade sobre a lista oficial.

O pacote [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) do repositório do card configura os dois, além de `sensor.nintendo_switch_current_game_name` para automações.

O sysmodule ainda lê `switch/switch-ha-native/titles.txt` se ele existir (separador `;` ou `:`) para preencher *Current Game*. Instaladores anteriores ao 1.1.0 criavam esse arquivo; ele pode ser apagado quando o Home Assistant já estiver resolvendo os nomes.

---

## Compatibilidade

| Componente | Versão testada |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

Outras versões de Atmosphère, firmware ou Home Assistant não foram testadas; usá-las é por sua conta e risco.

---

## Arquitetura e tecnologias

- **Sysmodule:** C++ sobre [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) (libstratosphere), em `sysmodule/`. Usa um heap fixo de 64 KiB, sockets BSD em `bsd:s`, `pm:dmnt` para o aplicativo em execução e `psm` para os dados da bateria, e lê o `config.ini` do cartão SD.
- **Cliente MQTT:** uma implementação mínima de MQTT 3.1.1. A cada 30 segundos abre uma conexão TCP, envia `CONNECT` (clean session, usuário e senha, keep-alive de 30 s), aguarda o `CONNACK`, publica todos os registros de discovery e estados com retain e QoS 0, e fecha o socket. Não há TLS, nem assinaturas, nem tópico de disponibilidade.
- **Discovery do Home Assistant:** tópicos de configuração `homeassistant/<component>/<id>/<entity>/config` (prefixo configurável com `mqtt_topic_prefix`) e tópicos de estado `switch_ha/<id>/<entity>`.
- **Instalador:** C sobre libnx, em `installer/`. O `switch-ha-native.nsp` do sysmodule é embutido com `.incbin` a partir de `installer/romfs/` e gravado no cartão SD.
- **CI:** GitHub Actions ([`build-installer.yml`](../../.github/workflows/build-installer.yml)) compila o sysmodule (Atmosphere-libs fixado em `6cc765fc`) e o instalador no contêiner `devkitpro/devkita64`, e envia o NSP e o NRO como artefato.

---

## Compilar a partir do código-fonte

Requisitos: devkitPro com devkitA64 e libnx (`DEVKITPRO` definido) e o submódulo [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) para o sysmodule.

```sh
git submodule update --init --recursive
make
```

`make` compila o sysmodule, copia seu NSP para `installer/romfs/switch-ha-native.nsp`, compila o instalador e grava `dist/switch-ha-native.nro`. Para usar uma cópia existente do Atmosphere-libs em vez do submódulo:

```sh
make ATMOSPHERE_LIBS=/caminho/para/Atmosphere-libs
```

`make sysmodule`, `make installer` e `make clean` também estão disponíveis.

O GitHub Actions compila ambos: o sysmodule contra o Atmosphere-libs fixado em `6cc765fc` (Atmosphère 1.10.1) com uma correção de tipos da libnx de uma linha e, depois, o instalador com esse sysmodule embutido; os dois são enviados como artefato. Os procedimentos de release e de documentação estão em [docs/MAINTAINING.md](../MAINTAINING.md) (em inglês).

---

## Autor e licença

Mantido por **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native é um port nativo reduzido inspirado no [Switch Assistant](https://github.com/ErSeraph/switch-assistant) de ErSeraph, distribuído sob a licença MIT. Ele mantém apenas a telemetria MQTT nativa do Stratosphere.

Publicado sob a licença MIT: veja [LICENSE](../../LICENSE) e [NOTICE.md](../../NOTICE.md).
