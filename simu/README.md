# Chain Captain Simulator

[English](README.md) | [简体中文](README.zh-CN.md)

The SDL simulator reuses the firmware applications and assets through `apps` and `assets`.
Complete [asset and link preparation](../docs/ASSETS.md) from the repository root first.
Linux/WSL is the documented build environment. The following commands start at the repository root:

```sh
sudo apt install build-essential cmake libsdl2-dev
cd simu
python3 fetch_repos.py
cmake -S . -B build
cmake --build build -j
./build/chain_captain_simulator
```

The simulator requires a working graphical desktop or WSLg. Its dependencies are separate
from the firmware's `components/` directory. Fetching them applies the shared M5GFX patch.

Start the [web debugger](debugger/README.md) in another terminal. Add a **Joystick** fixture
for either added app; add **Mono** to preview the snake board on a virtual matrix.
The debugger supplies virtual device inputs. ESP-NOW functions return simulated results and
send no radio traffic, so the remote screen is an interaction preview rather than a physical
StackChan controller. Hardware behaviour must be verified on the corresponding devices.

If Windows setup used copied folders instead of symlinks, rerun `python tools/prepare_workspace.py`
from the repository root after editing shared applications or assets. Local simulator storage
under `.chain-captain-storage/` is not part of the distribution.
