# 第三方说明

[English](THIRD_PARTY.md) | [简体中文](THIRD_PARTY.zh-CN.md)

应用框架来自 M5Stack，详见[上游来源](UPSTREAM.zh-CN.md)和保留的 [MIT 许可](LICENSE)。
再分发时应保留版权和许可声明。

| 资源 | 保留的声明 |
| --- | --- |
| Noto Sans 字体 | [SIL 开放字体许可](main/assets/licenses/NotoSans-OFL.txt) |
| Material 图标 | [Apache 2.0 许可](main/assets/licenses/Material-Icons-Apache-2.0.txt) |
| Noto Emoji 资源 | [许可概要](main/assets/licenses/Noto-Emoji-LICENSE.txt)、[Apache 全文](main/assets/licenses/Noto-Emoji-Apache-2.0.txt)、[上游说明](main/assets/licenses/Noto-Emoji-README.md) |
| 调试器 Limelight 字体 | [SIL 开放字体许可](simu/debugger/web/Limelight-OFL.txt) |
| Elthen 猫咪素材（不随仓库提供） | [原始来源说明](main/assets/licenses/Elthen-Cat-Sprites.txt)、[本地准备](docs/ASSETS.zh-CN.md) |

猫咪素材具有单独的使用和再分发条款。作者的[当前许可页](https://www.patreon.com/elthen/posts/licensing-27430241)
按取得日期区分适用许可，并限制素材及修改后素材的再分发。请保留适用于所取得副本的条款。
本仓库仅提供准备说明和裁切坐标，不包含图集、拆分像素或生成的猫咪像素数组。

## 下载的依赖

固件依赖及版本见 [repos.json](repos.json)、[main/idf_component.yml](main/idf_component.yml)
及 [dependencies.lock](dependencies.lock)。模拟器使用单独的[清单](simu/repos.json)；
调试器具有 [Python 项目清单](simu/debugger/pyproject.toml)和锁定文件。

依赖包括 mooncake、mooncake_log、smooth_ui_toolkit、M5GFX、ArduinoJson、LVGL、
esp-wifi-connect、ESP-NOW、Espressif 驱动和 M5Stack 组件；模拟器还使用 SDL2 与 ZeroMQ。
各依赖的源码许可为准。下载脚本获取的仓库保留自身声明，本仓库不打包本地依赖副本。
M5GFX 与 esp-wifi-connect 补丁保留在 `patches/` 中。
