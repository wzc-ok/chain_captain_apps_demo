# Simulator web debugger

[English](README.md) | [简体中文](README.zh-CN.md)

First build and start the [simulator](../README.md). Install Python 3.10 or newer and `uv`.
In another terminal, start from the repository root:

```sh
cd simu/debugger
uv sync
uv run server.py
```

Open <http://127.0.0.1:8765> in the same computer's browser. Add virtual **Joystick** and,
optionally, **Mono** devices to provide inputs for the added applications. This is a local
simulator tool; it does not flash the Captain or connect to a physical StackChan receiver.
Keep its dependency lockfile when reproducing the debugger environment.
