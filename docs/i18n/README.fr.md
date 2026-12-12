<div align="center">

<img src="../../assets/logo.png" alt="Logo de Switch HA Native" width="96">

# Switch HA Native

**Sysmodule natif pour Atmosphère qui publie la télémétrie de la Nintendo Switch vers Home Assistant via MQTT.**

[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](https://www.nintendo.com/switch/)
[![Atmosphère](https://img.shields.io/badge/Atmosph%C3%A8re-1.10.1-blue?style=for-the-badge)](https://github.com/Atmosphere-NX/Atmosphere/releases/tag/1.10.1)
[![Firmware](https://img.shields.io/badge/Firmware-21.1.0-red?style=for-the-badge)](#compatibilité)
[![Home Assistant MQTT](https://img.shields.io/badge/Home%20Assistant-MQTT-41BDF5?style=for-the-badge&logo=homeassistant&logoColor=white)](https://www.home-assistant.io/integrations/mqtt/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](#auteur-et-licence)
[![Latest Release](https://img.shields.io/github/v/release/rachosol/switch-ha-native-port?style=for-the-badge&label=Release)](https://github.com/rachosol/switch-ha-native-port/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/rachosol/switch-ha-native-port/build-installer.yml?style=for-the-badge&label=Build)](https://github.com/rachosol/switch-ha-native-port/actions/workflows/build-installer.yml)

<p><a href="../../README.md">English</a> · <a href="README.es.md">Español</a> · <a href="README.pt.md">Português</a> · <strong>Français</strong> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <a href="README.zh-CN.md">简体中文</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.ru.md">Русский</a></p>

</div>

---

## Fonctionnalités principales

- **Sysmodule natif :** un module système `boot2` de Stratosphere (program ID `00FF000053484102`) qui démarre avec la console ; aucun overlay ni aucune application homebrew ne doit rester ouvert.
- **Découverte Home Assistant :** la console apparaît comme appareil *Nintendo Switch* via la découverte MQTT, sans aucun YAML côté Home Assistant.
- **Télémétrie du jeu et de la batterie :** état de la console, jeu en cours (Title ID et nom), niveau de batterie, tension, température, santé, état de charge et un compteur heartbeat.
- **Installateur en une étape :** un NRO libnx qui embarque le sysmodule, l'installe ou le met à jour, et n'écrase jamais un `config.ini` existant.
- **Noms des jeux dans Home Assistant :** les noms sont résolus à partir d'une liste dans Home Assistant ; ajouter ou corriger un nom ne nécessite donc jamais de retirer la carte SD.
- **Télémétrie uniquement :** streaming, RTSP, overlay, jeton HTTP Home Assistant, allumage/extinction à distance, notifications, audio, luminosité et fonctions des manettes sont volontairement exclus.

---

## Entités publiées

Toutes les entités appartiennent à un seul appareil, *Nintendo Switch*. Les topics d'état sont `switch_ha/<id>/<entity>`, où `<id>` est le client ID MQTT dont tout caractère autre qu'une lettre ou un chiffre est remplacé par `_` (`switch_ha_native` par défaut). Les enregistrements de découverte et les états sont publiés en mode retain, environ toutes les 30 secondes.

| Entité | Type | Unité | Remarques |
|---|---|---|---|
| Console State (`console_state`) | `sensor` | — | `running` tant qu'un jeu ou une application est ouvert, sinon `home`. |
| Game Running (`game_running`) | `binary_sensor` | — | `ON` / `OFF`. |
| Current Game ID (`current_game_id`) | `sensor` | — | Title ID hexadécimal à 16 chiffres, ou `none`. |
| Current Game (`current_game_title`) | `sensor` | — | Nom tiré de `switch/switch-ha-native/titles.txt` si ce fichier existe et contient le jeu ; sinon le Title ID ; `none` lorsqu'aucun jeu n'est en cours. |
| Battery Level (`battery`) | `sensor` | % | Classe d'appareil `battery`. |
| Battery Voltage (`battery_voltage`) | `sensor` | mV | Classe d'appareil `voltage`. |
| Battery Temperature (`battery_temperature`) | `sensor` | °C | Classe d'appareil `temperature`, une décimale. |
| Battery Health (`battery_health`) | `sensor` | % | Pourcentage d'usure de la batterie indiqué par le service d'alimentation de la console, une décimale. |
| Is Charging (`charging`) | `binary_sensor` | — | `ON` lorsqu'un chargeur est branché, sinon `OFF`. |
| Telemetry Heartbeat (`telemetry_heartbeat`) | `sensor` | — | Compteur de la boucle de 5 secondes du sysmodule depuis le démarrage ; s'il cesse d'augmenter, la console est éteinte ou hors ligne. |

Home Assistant construit les entity ID à partir des noms de l'appareil et de l'entité, par exemple `sensor.nintendo_switch_battery_level` ou `binary_sensor.nintendo_switch_is_charging`. À chaque publication, le sysmodule efface aussi les enregistrements de découverte retenus des entités de versions antérieures (luminosité, volume, manettes, RTSP, boutons de redémarrage/extinction, notifications, etc.), afin qu'elles disparaissent de Home Assistant.

---

## Installation et prérequis

- Une Nintendo Switch sous Atmosphère (voir [Compatibilité](#compatibilité)) avec le Homebrew Menu.
- Un accès réseau depuis la console vers un broker MQTT, joignable par adresse IPv4.
- Home Assistant avec l'intégration MQTT, et un utilisateur MQTT pour la console.

### Téléchargement

Récupérez `switch-ha-native.nro` depuis la [dernière release](https://github.com/rachosol/switch-ha-native-port/releases/latest). La release contient aussi `titles.txt` (la liste officielle des noms de jeux) et `SHA256SUMS.txt` ; vérifiez le NRO avec ce fichier avant de le copier :

```sh
sha256sum -c SHA256SUMS.txt
```

Copiez le NRO dans `switch/switch-ha-native/` sur la carte SD et lancez-le depuis le Homebrew Menu. Ses textes à l'écran sont en espagnol : appuyez sur **A** pour installer ou mettre à jour et sur **+** pour quitter. Redémarrez ensuite complètement la console.

### Ce qui est installé

| Chemin sur la carte SD | Rôle |
|---|---|
| `atmosphere/contents/00FF000053484102/exefs.nsp` | Le sysmodule, embarqué dans l'installateur. |
| `atmosphere/contents/00FF000053484102/flags/boot2.flag` | Lance le sysmodule au démarrage. |
| `switch/switch-ha-native/config.ini` | Paramètres MQTT. Créé uniquement s'il n'existe pas ; un fichier existant n'est jamais écrasé. |

L'installateur supprime également un ancien `boot2.flag` à la racine du dossier de contenu. Si une configuration existe dans l'ancien dossier `switch/switch-ha/`, elle est copiée vers `switch/switch-ha-native/config.ini` et cet ancien dossier est supprimé. Depuis l'installateur 1.1.0, aucun `titles.txt` n'est créé : les noms des jeux sont résolus dans Home Assistant (voir [Noms des jeux dans Home Assistant](#noms-des-jeux-dans-home-assistant)). Le sysmodule écrit un fichier de diagnostic, `switch/.switch-ha-native-status.ini`, toutes les 5 secondes (codes de résultat de connexion et MQTT, sans identifiants).

### Configuration de la Switch

Un nouveau `switch/switch-ha-native/config.ini` est un modèle vide :

```ini
mqtt_host=
mqtt_port=1883
mqtt_username=
mqtt_password=
```

- `mqtt_host`, `mqtt_username` et `mqtt_password` sont obligatoires ; le sysmodule ne se connecte pas tant que l'un d'eux est vide.
- `mqtt_host` doit être une adresse IPv4 ; les noms d'hôte DNS ne sont pas résolus.
- `mqtt_port` vaut `1883` par défaut. La connexion est en TCP simple (sans TLS) ; utilisez donc un broker sur un réseau local de confiance.
- Le client ID, le nom d'utilisateur et le mot de passe ne doivent pas dépasser 111 caractères au total, car le paquet de connexion utilise une longueur sur un seul octet.
- Clés facultatives : `mqtt_client_id` (par défaut `switch-ha-native` ; il définit aussi l'ID de l'appareil et des topics) et `mqtt_topic_prefix` (le préfixe de découverte, par défaut `homeassistant`).
- Il n'y a pas de broker intégré (supprimé en 1.2.0) : chaque installation a besoin de son propre `mqtt_host`.

Ne commitez ni ne partagez jamais un `config.ini` contenant de vrais identifiants.

#### Mises à jour et `config.ini`

- Installer ou mettre à jour ne modifie jamais une valeur d'un `config.ini` existant.
- Depuis l'installateur 1.2.0, si une clé obligatoire (`mqtt_host`, `mqtt_username`, `mqtt_password`) manque, l'installateur l'ajoute **vide** à la fin du fichier et l'affiche à l'écran. Renseignez-la avant de redémarrer la console : sans elle, aucune télémétrie n'est envoyée.
- **Mise à jour depuis la 1.1.0 ou antérieure :** les configurations migrées de l'ancienne arborescence `switch/switch-ha/` peuvent ne pas avoir de ligne `mqtt_host` ; les sysmodules précédents utilisaient alors une adresse de broker codée en dur. Ce repli n'existe plus : vérifiez donc que votre `config.ini` contient `mqtt_host=<IPv4 de votre broker>` avant d'installer la 1.2.0.
- Le fichier d'état `switch/.switch-ha-native-status.ini` indique le résultat dans `mqtt_config_result` :

| Valeur | Signification |
| :---: | :--- |
| `0` | Configuration complète |
| `-1` | `config.ini` introuvable |
| `-2` | `config.ini` vide, de 1 Kio ou plus, ou illisible |
| `-3` | `mqtt_host` absent ou vide |
| `-4` | `mqtt_username` absent ou vide |
| `-5` | `mqtt_password` absent ou vide |

Tout changement futur des clés de `config.ini` sera indiqué dans les notes de release et dans cette section (voir [docs/MAINTAINING.md](../MAINTAINING.md#changes-that-affect-configini), en anglais).

### Configurer MQTT dans Home Assistant

Home Assistant recommande son application officielle **Mosquitto broker**.

1. Dans Home Assistant, ouvrez **Settings → Apps → App store**, recherchez **Mosquitto broker**, installez-le et démarrez-le.
2. Ouvrez l'onglet **Configuration** de l'application et ajoutez un login dédié à la console, avec un mot de passe long et unique :

   ```yaml
   logins:
     - username: switch_ha
       password: replace-with-a-long-unique-password
   ```

   Enregistrez et redémarrez l'application Mosquitto broker. Ne réutilisez pas un compte administrateur de Home Assistant.
3. Dans **Settings → Devices & services**, ajoutez l'intégration **MQTT** si elle n'est pas déjà présente. Vérifiez que la découverte MQTT est activée avec le préfixe `homeassistant`.
4. Trouvez l'adresse IPv4 locale de l'hôte du broker et complétez la configuration de la Switch :

   ```ini
   mqtt_host=192.168.1.10
   mqtt_port=1883
   mqtt_username=switch_ha
   mqtt_password=replace-with-a-long-unique-password
   ```

5. Redémarrez complètement la Switch. L'appareil *Nintendo Switch* devrait apparaître via la découverte MQTT en une minute environ.

La [documentation MQTT de Home Assistant](https://www.home-assistant.io/integrations/mqtt/) couvre l'installation du broker, la configuration de l'intégration et les logins supplémentaires.

### Noms des jeux dans Home Assistant

La console publie le Title ID du jeu en cours (`current_game_id`) et Home Assistant résout le nom :

1. **Liste officielle :** copiez [`home-assistant/titles.txt`](../../home-assistant/titles.txt) (environ 17 700 titres, une ligne `TitleID;Nom` par titre, UTF-8), également joint à chaque release, vers `/config/nintendo_switch/titles.txt`.
2. **Catalogue personnel :** homebrews, portages et corrections se modifient depuis la [Nintendo Switch Card](https://github.com/rachosol/nintendo-switch-card) par un appui long sur le jeu ; ils sont prioritaires sur la liste officielle.

Le package [`examples/game_catalog.yaml`](https://github.com/rachosol/nintendo-switch-card/blob/main/examples/game_catalog.yaml) du dépôt de la carte configure les deux, ainsi que `sensor.nintendo_switch_current_game_name` pour les automatisations.

Le sysmodule lit toujours `switch/switch-ha-native/titles.txt` s'il existe (séparateur `;` ou `:`) pour remplir *Current Game*. Les installateurs antérieurs à 1.1.0 créaient ce fichier ; il peut être supprimé dès que Home Assistant résout les noms.

---

## Compatibilité

| Composant | Version testée |
|---|---|
| Atmosphère | 1.10.1 |
| Horizon OS (firmware) | 21.1.0 |
| Home Assistant | 2026.12.0 |

Les autres versions d'Atmosphère, du firmware ou de Home Assistant n'ont pas été testées ; leur utilisation est à vos risques et périls.

---

## Architecture et technologies

- **Sysmodule :** C++ sur [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) (libstratosphere), dans `sysmodule/`. Il utilise un tas fixe de 64 Kio, des sockets BSD sur `bsd:s`, `pm:dmnt` pour l'application en cours et `psm` pour les données de batterie, et lit `config.ini` sur la carte SD.
- **Client MQTT :** une implémentation minimale de MQTT 3.1.1. Toutes les 30 secondes, il ouvre une connexion TCP, envoie `CONNECT` (clean session, nom d'utilisateur et mot de passe, keep-alive de 30 s), attend le `CONNACK`, publie tous les enregistrements de découverte et les états en retain avec QoS 0, puis ferme le socket. Il n'y a ni TLS, ni abonnement, ni topic de disponibilité.
- **Découverte Home Assistant :** topics de configuration `homeassistant/<component>/<id>/<entity>/config` (préfixe configurable avec `mqtt_topic_prefix`) et topics d'état `switch_ha/<id>/<entity>`.
- **Installateur :** C sur libnx, dans `installer/`. Le `switch-ha-native.nsp` du sysmodule est embarqué avec `.incbin` depuis `installer/romfs/` et écrit sur la carte SD.
- **CI :** GitHub Actions ([`build-installer.yml`](../../.github/workflows/build-installer.yml)) compile le sysmodule (Atmosphere-libs figé sur `6cc765fc`) et l'installateur dans le conteneur `devkitpro/devkita64`, puis publie le NSP et le NRO comme artefact.

---

## Compiler depuis les sources

Prérequis : devkitPro avec devkitA64 et libnx (`DEVKITPRO` défini), et le sous-module [Atmosphere-libs](https://github.com/Atmosphere-NX/Atmosphere-libs) pour le sysmodule.

```sh
git submodule update --init --recursive
make
```

`make` compile le sysmodule, copie son NSP vers `installer/romfs/switch-ha-native.nsp`, compile l'installateur et écrit `dist/switch-ha-native.nro`. Pour utiliser une copie existante d'Atmosphere-libs à la place du sous-module :

```sh
make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs
```

`make sysmodule`, `make installer` et `make clean` sont également disponibles.

GitHub Actions compile les deux : le sysmodule contre Atmosphere-libs figé sur `6cc765fc` (Atmosphère 1.10.1) avec un correctif de type libnx d'une ligne, puis l'installateur qui embarque ce sysmodule ; les deux sont publiés comme artefact. Les procédures de release et de documentation se trouvent dans [docs/MAINTAINING.md](../MAINTAINING.md) (en anglais).

---

## Auteur et licence

Maintenu par **Ramiro Choperena** — [github.com/rachosol](https://github.com/rachosol)

Switch HA Native est un portage natif allégé inspiré de [Switch Assistant](https://github.com/ErSeraph/switch-assistant) par ErSeraph, distribué sous licence MIT. Il ne conserve que la télémétrie MQTT native de Stratosphere.

Publié sous licence MIT : voir [LICENSE](../../LICENSE) et [NOTICE.md](../../NOTICE.md).
