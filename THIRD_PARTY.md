# Third-party notices

[English](THIRD_PARTY.md) | [简体中文](THIRD_PARTY.zh-CN.md)

The application framework comes from M5Stack; see [upstream attribution](UPSTREAM.md) and
the retained [MIT license](LICENSE). Keep copyright and license notices when redistributing.

| Resource | Retained notice |
| --- | --- |
| Noto Sans fonts | [SIL Open Font License](main/assets/licenses/NotoSans-OFL.txt) |
| Material icons | [Apache License 2.0](main/assets/licenses/Material-Icons-Apache-2.0.txt) |
| Noto Emoji resources | [License overview](main/assets/licenses/Noto-Emoji-LICENSE.txt), [Apache text](main/assets/licenses/Noto-Emoji-Apache-2.0.txt), [upstream notes](main/assets/licenses/Noto-Emoji-README.md) |
| Limelight debugger font | [SIL Open Font License](simu/debugger/web/Limelight-OFL.txt) |
| Elthen Cat sprites (not bundled) | [Retained source notice](main/assets/licenses/Elthen-Cat-Sprites.txt), [local preparation](docs/ASSETS.md) |

The Cat artwork has separate usage and redistribution conditions. The creator's
[current licensing page](https://www.patreon.com/elthen/posts/licensing-27430241) distinguishes
licenses by acquisition date and restricts redistribution of the assets, including modified
assets. Preserve the terms applicable to your copy. This repository provides only preparation
instructions and crop coordinates, not the sheet, extracted pixels or generated Cat arrays.

## Downloaded dependencies

Firmware dependencies and revisions are in [repos.json](repos.json) and
[main/idf_component.yml](main/idf_component.yml), with [dependencies.lock](dependencies.lock).
The simulator has its own [manifest](simu/repos.json); the debugger has a
[Python project manifest](simu/debugger/pyproject.toml) and lockfile.

These include mooncake, mooncake_log, smooth_ui_toolkit, M5GFX, ArduinoJson, LVGL,
esp-wifi-connect, ESP-NOW, Espressif drivers and M5Stack components; the simulator also uses
SDL2 and ZeroMQ. Their source licenses remain authoritative. Download scripts retrieve
their repositories with existing notices; local dependency copies are not bundled here.
The supplied M5GFX and esp-wifi-connect patches are retained in `patches/`.
