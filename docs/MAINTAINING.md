# Maintaining Switch HA Native

Procedures for maintainers: cutting a release, keeping the README and its translations current, and what CI does.

## Releasing

Releases are cut by hand from a commit whose NRO was built by GitHub Actions, so the published file is exactly the one tested on a console.

1. **Bump the version.** Set `APP_VERSION` in `installer/Makefile`.
2. **Rebuild the sysmodule only if `sysmodule/` changed.** CI cannot build it (it needs Atmosphere-libs), so build it locally with `make` (or `make ATMOSPHERE_LIBS=/path/to/Atmosphere-libs`) and commit the updated `installer/romfs/switch-ha-native.nsp`. If `sysmodule/` did not change, leave the committed NSP untouched.
3. **Let CI build the installer.** Push the branch and wait for the **Build installer** workflow to pass. Download its `switch-ha-native-installer` artifact, copy the NRO to `dist/switch-ha-native.nro`, then commit and push.
4. **Test on a console.** Install that NRO, restart the console completely and confirm the device and its entities update in Home Assistant. Write down the firmware, Atmosphère and Home Assistant versions used.
5. **Build the release assets from the commit.** Use `git show` rather than copying from the working tree: `home-assistant/titles.txt` is marked `-text` in `.gitattributes`, and `git show` keeps it byte-for-byte with LF line endings.

   ```sh
   v=1.1.0; mkdir -p rel
   git show HEAD:dist/switch-ha-native.nro > rel/switch-ha-native.nro
   git show HEAD:home-assistant/titles.txt > rel/titles.txt
   (cd rel && sha256sum switch-ha-native.nro titles.txt > SHA256SUMS.txt)
   gh release create "v$v" --target main --title "v$v" --notes-file notes.md \
     rel/switch-ha-native.nro rel/titles.txt rel/SHA256SUMS.txt
   ```

   The notes (`notes.md`, kept outside the repository) state what changed, the SHA-256 prefixes of the sysmodule NSP and the NRO, and the firmware/Atmosphère versions tested. Never attach a `config.ini` or any credentials.
6. **Verify the published files.** Download the release assets and check them against `SHA256SUMS.txt` and the committed NRO:

   ```sh
   gh release download "v$v" -D check
   (cd check && sha256sum -c SHA256SUMS.txt)
   sha256sum check/switch-ha-native.nro dist/switch-ha-native.nro
   ```

7. **Update the documentation** if the tested versions or behaviour changed (see below).

## Updating the README

### Languages

- `README.md` (English) is the source. Complete translations live in `docs/i18n/README.es.md` (Spanish) and `docs/i18n/README.pt-BR.md` (Brazilian Portuguese).
- All three files keep the same structure: same sections, order, tables and code blocks. Translations are full translations, not summaries. Code identifiers, file paths, YAML/INI keys, entity IDs and Home Assistant UI labels stay as they are.
- Update all three in the same commit.
- Anchor links (badges, the license link, cross-references) must match each file's own headings under GitHub's slug rules (lower case, spaces to `-`, punctuation such as `&` removed, accented letters kept). Renaming a heading means updating the links to it.
- Adding a language: create `docs/i18n/README.<code>.md` with the same structure and add an entry to the language switcher in **every** README, marking the current language with `<strong>`.

### Badges

In this order, at the top of every README, all with `?style=for-the-badge`:

| Badge | Kind | Links to |
|---|---|---|
| Platform: Nintendo Switch | static | nintendo.com |
| Atmosphère 1.10.1 | static, must match *Compatibility* | the Atmosphère release |
| Firmware 21.1.0 | static, must match *Compatibility* | the Compatibility section |
| Home Assistant MQTT | static | Home Assistant MQTT documentation |
| License MIT | static | the Author & License section |
| Latest Release | updates itself (`github/v/release`) | the repository's releases |
| Build | updates itself (`github/actions/workflow/status`) | the **Build installer** workflow |

Change the Atmosphère and firmware badges only after testing the new versions on a console, together with the *Compatibility* table. Use only shields.io or GitHub badges, each linked to its source.

### When to update

Update the README and both translations in the same commit as the change they describe:

- installer behaviour (*What it installs*, SD card paths, `config.ini` template);
- versions actually tested on a console (*Compatibility* and badges);
- build or CI steps (*Build from Source*, this file);
- published entities, topics or discovery behaviour (*Published Entities*, *Architecture & Tech Stack*);
- the game-name flow with the Nintendo Switch Card.

Mention version numbers only where they matter (for example "since installer 1.1.0") and link the latest release instead of hard-coding download URLs.

### Rules

- Never include real hosts, user names, passwords or tokens. Use the placeholders `192.168.1.10`, `switch_ha` and `replace-with-a-long-unique-password`.
- Keep the attribution to ErSeraph's [Switch Assistant](https://github.com/ErSeraph/switch-assistant) and the links to `LICENSE` and `NOTICE.md`.
- Before pushing, check every relative link and image from both the repository root and `docs/i18n/` (paths there start with `../../`), and that code blocks still match the files they describe.

### Screenshots

There are none yet. If added, put them in `docs/screenshots/`, reference them from all three languages (`docs/screenshots/...` from the root, `../screenshots/...` from `docs/i18n/`) and add a *Screenshots* section after the header.

## Continuous integration

`.github/workflows/build-installer.yml` (**Build installer**) runs on pushes that touch `installer/**` or the workflow file, on pull requests, and manually (`workflow_dispatch`). In the `devkitpro/devkita64:latest` container it:

1. checks out the repository (without submodules);
2. builds the installer with `make -C installer`, embedding the committed `installer/romfs/switch-ha-native.nsp` (the sysmodule is never built in CI);
3. checks that the installer no longer embeds a title database (`switch_ha_titles_txt` absent from `installer/source/resources.s`) and that the NRO is under 700,000 bytes;
4. prints the SHA-256 of the NRO and the embedded NSP;
5. uploads `installer/switch-ha-native.nro` as the `switch-ha-native-installer` artifact.

Changes under `sysmodule/` alone do not trigger the workflow; they reach CI only through the committed NSP in `installer/romfs/`.
