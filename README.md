# Chain Captain Apps

[English](README.md) | [简体中文](README.zh-CN.md)

Two applications for M5Stack Chain Captain: **StackChan Remote** and **Chain Snake**.
Built on the official [M5Stack Chain Captain User Demo](https://github.com/m5stack/M5Chain-Captain-UserDemo/tree/d73c3b2b0201f832db9a2338b01147b0c45e0d42), with its launcher,
hardware abstraction, existing applications and desktop simulator retained.
This is an independently maintained extension. See [upstream attribution](UPSTREAM.md).

| Application | What it does | Hardware |
| --- | --- | --- |
| StackChan Remote | Joystick control of StackChan yaw and pitch over ESP-NOW | Chain Captain, Chain Joystick, compatible StackChan receiver firmware |
| Chain Snake | An 8 × 8 snake game with pause/resume and disconnect handling | Chain Captain and Chain Joystick; optional Chain Mono |

## Before building

The inherited Cat screensaver uses separately licensed artwork. Its sprite sheet, extracted
frames and generated pixel arrays are **not included**. Both firmware and simulator builds
need those resources. Obtain the sheet from the creator and follow [asset preparation](docs/ASSETS.md)
before building. The preparation script works locally and also restores simulator links.

The remaining application code and resources are included. Dependencies are retrieved using
the supplied versioned manifests and patches.

## Quick start

1. Prepare the [local artwork and simulator paths](docs/ASSETS.md).
2. Follow [firmware build instructions](docs/BUILD.md), using ESP-IDF 5.5.5.
3. Connect a Chain Joystick to either Captain port and select an application in the launcher.
4. For the remote, open **ESPNOW.REMOTE → Receiver** on StackChan, with channel **1** and receiver ID **1**.

See [controls and hardware setup](docs/USAGE.md) for both applications.
For desktop interaction, use the [simulator](simu/README.md) and its [web debugger](simu/debugger/README.md).
Simulator ESP-NOW calls are stubs; they do not control a physical StackChan.

## Repository guide

| Path | Purpose |
| --- | --- |
| `main/apps/app_stackchan_remote/` | Remote application and pose packet |
| `main/apps/app_chain_snake/` | Game logic and screen rendering |
| `main/hal/`, `simu/hal/` | Hardware and simulator implementations |
| `main/assets/` | Shared resources, manifest and conversion tools |
| `repos.json`, `patches/`, `dependencies.lock` | Firmware dependencies and patches |
| `simu/` | Desktop simulator and debugger |
| `tests/chain_snake_test.cpp` | Host test for snake game logic |
| `tools/prepare_workspace.py` | Local artwork preparation and simulator path setup |

## License and credits

The project retains the upstream [MIT license](LICENSE) and M5Stack copyright notices.
Fonts, icons, artwork and downloaded libraries have their own terms; see
[third-party notices](THIRD_PARTY.md). The root MIT license does not relicense the Cat artwork.
