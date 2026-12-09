# 固件构建

[English](BUILD.md) | [简体中文](BUILD.zh-CN.md)

使用 Git、Python 3.10 或更新版本，以及上游文档指定的 ESP-IDF **5.5.5** 工具链。
目标为 ESP32-S3（Chain Captain C160）；默认配置选择 8 MB Flash 与八线 PSRAM。
保留 `sdkconfig.defaults`、`partitions.csv` 和 `dependencies.lock`。
本地 `sdkconfig` 和编译产物不随仓库提供。

先完成[素材准备](ASSETS.zh-CN.md)。在已激活 ESP-IDF 环境的终端中，从仓库根目录执行：

```sh
python fetch_repos.py
idf.py build
```

下载脚本读取 `repos.json`，并应用 M5GFX 字体补丁和 esp-wifi-connect 线程安全补丁。
请保留这些补丁。ESP-IDF 使用锁定文件解析 `main/idf_component.yml` 中的依赖；
ESP-NOW 固定为 2.5.3。

仅在连接目标 Captain 的电脑上烧录，将 `PORT` 替换为实际串口：

```sh
idf.py -p PORT flash monitor
```

使用 Ctrl+] 退出串口监视器。如使用 Espressif Installation Manager 而非已激活终端，
上游提供的替代命令为 `eim run "idf.py build" v5.5.5`。

## 主机逻辑测试

已有测试覆盖贪吃蛇模型，不覆盖硬件或完整固件。使用 C++17 编译器，从仓库根目录运行
（Linux／WSL 示例）：

```sh
mkdir -p build-host
g++ -std=c++17 tests/chain_snake_test.cpp main/apps/app_chain_snake/snake_game.cpp -o build-host/chain_snake_test
./build-host/chain_snake_test
```

SDL 桌面目标见[模拟器说明](../simu/README.zh-CN.md)。
