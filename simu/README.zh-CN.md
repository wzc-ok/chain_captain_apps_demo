# Chain Captain 模拟器

[English](README.md) | [简体中文](README.zh-CN.md)

SDL 模拟器通过 `apps` 和 `assets` 共用固件应用与资源。请先从仓库根目录完成
[素材和链接准备](../docs/ASSETS.zh-CN.md)。以下使用 Linux／WSL 构建环境，
命令从仓库根目录开始执行：

```sh
sudo apt install build-essential cmake libsdl2-dev
cd simu
python3 fetch_repos.py
cmake -S . -B build
cmake --build build -j
./build/chain_captain_simulator
```

模拟器需要可用的图形桌面或 WSLg。模拟器依赖与固件的 `components/` 目录分开，
获取依赖时会应用共用的 M5GFX 补丁。

在另一终端启动[网页调试器](debugger/README.zh-CN.md)。为新增应用添加 **Joystick**
虚拟设备；贪吃蛇还可添加 **Mono**，预览虚拟点阵上的棋盘。
调试器提供虚拟设备输入。ESP-NOW 函数仅返回模拟结果，不发送无线数据，因此遥控器页面
用于交互预览，不能控制真实 StackChan。硬件行为需要在对应设备上验证。

如果 Windows 准备步骤使用目录副本而非符号链接，修改共用应用或资源后，应从仓库根目录
重新运行 `python tools/prepare_workspace.py`。模拟器的 `.chain-captain-storage/`
本地存储不属于发行内容。
