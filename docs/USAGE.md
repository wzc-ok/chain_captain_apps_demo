# Hardware and controls

[English](USAGE.md) | [简体中文](USAGE.zh-CN.md)

## StackChan Remote

Use a Chain Captain and a Chain Joystick connected to either side. On a StackChan with
compatible factory firmware, open **ESPNOW.REMOTE → Receiver**, channel **1**, receiver ID **1**.
The transmitter currently uses these fixed values. Open **StackChan Remote** in Captain's launcher.
No router or pairing step is used. The radio setup requires the Captain Wi-Fi state to be Off;
stop any active Wi-Fi connection or configuration session before opening the remote.

| Input | Action |
| --- | --- |
| Stick left/right | Change the yaw target |
| Stick up/down | Change the pitch target |
| Larger deflection | Move the target faster |
| Release stick | Hold the last commanded target |
| A button | Center target: yaw 0°, pitch 45° |
| PWR/Home | Exit to launcher |

The UI displays joystick input and commanded angles, not measured servo positions.
Yaw is limited to −128°…128° and pitch to 5°…85°. Opening the app sends no initial movement;
move the stick or press A to command a target. The application selects one detected joystick.
A stale/disconnected joystick stops new commands; there is no receiver acknowledgement or
measured-pose feedback. Keep the receiver channel and ID consistent with the transmitter.

## Chain Snake

Connect a Chain Joystick to either port and open **Chain Snake**. The head is light green,
the body green and food orange. Steer with the stick; a direct reversal is ignored.

| Input | Action |
| --- | --- |
| Move stick | Turn the snake |
| Click stick or press A | Start, pause, resume or play again |
| PWR/Home | Exit to launcher |

The game pauses when the joystick disconnects. Reconnect it, release any held switch and
press to resume. A Chain Mono is optional: it mirrors the 8 × 8 board and blinks the food pixel.
It may be connected or removed during play. No StackChan or wireless connection is needed
for the snake game.

For virtual Joystick and Mono devices, see the [simulator](../simu/README.md).
