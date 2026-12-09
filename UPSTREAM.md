# Upstream attribution

[English](UPSTREAM.md) | [简体中文](UPSTREAM.zh-CN.md)

Based on [M5Stack/M5Chain-Captain-UserDemo](https://github.com/m5stack/M5Chain-Captain-UserDemo/tree/d73c3b2b0201f832db9a2338b01147b0c45e0d42), commit
`d73c3b2b0201f832db9a2338b01147b0c45e0d42`. The original MIT license credits
M5Stack Technology CO LTD (2026); it and existing source notices are retained.

The initial application repository imported 416 files identical to that upstream commit,
omitting three upstream GitHub configuration files. The application revision used here is
`1129785e52dc0ed57dca2c87eaa4a6249153a1aa` from
[wzc-ok/Chain-Captain-Apps](https://github.com/wzc-ok/Chain-Captain-Apps).

The functional additions are StackChan Remote and Chain Snake. Supporting changes register
both applications and icons, add the ESP-NOW dependency and radio methods, extend Chain
joystick/Mono handling, and add equivalent simulator interfaces. A standalone snake logic
test is included. Compared with the pinned upstream tree, the application revision has
14 added files, 15 modified files and the three omitted GitHub configuration files.

This distribution adds bilingual documentation and a local preparation tool. Application
logic, build definitions, dependency manifests and patches retain their source contents.
The Cat sprite sheet, 78 extracted frames and 78 generated C pixel resources are omitted
and prepared locally under their separate license. Original resource names and declarations
are preserved so that application code can use the restored files without changes.

Existing official applications, the launcher and shared hardware support remain part of the
project. Inclusion does not imply M5Stack endorsement of these extensions.
