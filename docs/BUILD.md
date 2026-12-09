# Firmware build

[English](BUILD.md) | [简体中文](BUILD.zh-CN.md)

Use Git, Python 3.10 or newer, and the upstream documented ESP-IDF **5.5.5** toolchain.
The target is ESP32-S3 (Chain Captain C160); the supplied defaults select 8 MB flash and
octal PSRAM. Keep `sdkconfig.defaults`, `partitions.csv` and `dependencies.lock` together.
Local `sdkconfig` and build output are not distributed.

First complete [asset preparation](ASSETS.md). In an activated ESP-IDF terminal, from the
repository root, fetch dependencies and build:

```sh
python fetch_repos.py
idf.py build
```

The fetch script reads `repos.json` and applies the M5GFX font and esp-wifi-connect thread-safety
patches. Do not remove these patches. ESP-IDF resolves the dependencies in `main/idf_component.yml`
using the included lockfile; ESP-NOW is pinned to 2.5.3.

Flash only on the computer connected to the intended Captain. Replace `PORT` with its serial port:

```sh
idf.py -p PORT flash monitor
```

Exit the serial monitor with Ctrl+]. If using Espressif Installation Manager instead of an
activated shell, the upstream alternative is `eim run "idf.py build" v5.5.5`.

## Host logic test

The supplied test exercises the snake model, not the hardware or full firmware. With a C++17
compiler, run from the repository root (Linux/WSL example):

```sh
mkdir -p build-host
g++ -std=c++17 tests/chain_snake_test.cpp main/apps/app_chain_snake/snake_game.cpp -o build-host/chain_snake_test
./build-host/chain_snake_test
```

For the SDL desktop target, see [simulator instructions](../simu/README.md).
