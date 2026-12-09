# Chain Captain Apps

[English](README.md) | [简体中文](README.zh-CN.md)

面向 M5Stack Chain Captain 的两个应用：**StackChan 遥控器**和 **Chain Snake 贪吃蛇**。
基于 [M5Stack 官方 Chain Captain User Demo](https://github.com/m5stack/M5Chain-Captain-UserDemo/tree/d73c3b2b0201f832db9a2338b01147b0c45e0d42) 扩展，保留原有启动器、
硬件抽象层、官方应用和桌面模拟器。本项目独立维护，详见[上游来源](UPSTREAM.zh-CN.md)。

| 应用 | 功能 | 硬件 |
| --- | --- | --- |
| StackChan Remote | 通过摇杆和 ESP-NOW 控制 StackChan 的水平转向与俯仰 | Chain Captain、Chain Joystick、具有兼容接收固件的 StackChan |
| Chain Snake | 8 × 8 贪吃蛇，支持暂停、继续及断连处理 | Chain Captain、Chain Joystick；可选 Chain Mono |

## 构建前准备

继承的 Cat 屏保使用单独授权的美术素材。本仓库**不包含**其原始图集、拆分帧和生成的像素数组。
固件与模拟器构建都需要这些资源。请从作者处取得图集，按[素材准备说明](docs/ASSETS.zh-CN.md)
完成本地准备后再构建。准备脚本不访问网络，同时会恢复模拟器所需的链接。

其余应用代码和资源随仓库提供。第三方依赖通过附带的版本清单和补丁获取。

## 快速开始

1. 完成[本地素材和模拟器路径准备](docs/ASSETS.zh-CN.md)。
2. 使用 ESP-IDF 5.5.5，按[固件构建说明](docs/BUILD.zh-CN.md)构建。
3. 将 Chain Joystick 接入 Captain 任意一侧接口，从启动器选择应用。
4. 使用遥控器时，在 StackChan 上打开 **ESPNOW.REMOTE → Receiver**，设置频道 **1**、接收器 ID **1**。

两个应用的详细操作见[硬件与使用说明](docs/USAGE.zh-CN.md)。
桌面交互可使用[模拟器](simu/README.zh-CN.md)和[网页调试器](simu/debugger/README.zh-CN.md)。
模拟器中的 ESP-NOW 接口为空实现，不会控制真实 StackChan。

## 目录说明

| 路径 | 用途 |
| --- | --- |
| `main/apps/app_stackchan_remote/` | 遥控器应用及姿态数据包 |
| `main/apps/app_chain_snake/` | 贪吃蛇逻辑与界面 |
| `main/hal/`、`simu/hal/` | 硬件与模拟器实现 |
| `main/assets/` | 共用资源、清单和转换工具 |
| `repos.json`、`patches/`、`dependencies.lock` | 固件依赖与补丁 |
| `simu/` | 桌面模拟器与调试器 |
| `tests/chain_snake_test.cpp` | 贪吃蛇逻辑的主机测试 |
| `tools/prepare_workspace.py` | 本地素材准备与模拟器路径设置 |

## 许可与致谢

项目保留上游 [MIT 许可](LICENSE)及 M5Stack 版权声明。
字体、图标、美术素材和下载的依赖分别适用自身条款，见[第三方说明](THIRD_PARTY.zh-CN.md)。
根目录 MIT 许可不改变猫咪素材的授权范围。
