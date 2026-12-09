# 模拟器网页调试器

[English](README.md) | [简体中文](README.zh-CN.md)

先构建并启动[模拟器](../README.zh-CN.md)。安装 Python 3.10 或更新版本和 `uv`。
在另一终端从仓库根目录执行：

```sh
cd simu/debugger
uv sync
uv run server.py
```

在同一电脑的浏览器中打开 <http://127.0.0.1:8765>。添加虚拟 **Joystick**，
并按需添加 **Mono**，为新增应用提供输入。这是本地模拟器工具，不会烧录 Captain，
也不会连接真实 StackChan 接收端。复现调试器环境时请保留其依赖锁定文件。
