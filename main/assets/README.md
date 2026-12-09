# Shared assets

[English](README.md) | [简体中文](README.zh-CN.md)

This is the canonical asset tree for firmware and simulator. Sources are declared in
`manifest.json`; generated descriptors are in `res_c/`, with `assets.h` and `assets.cmake`.
Non-Cat generated resources are included so normal builds do not need full conversion.

The Cat artwork and its generated arrays must be prepared locally before either build.
See [asset preparation and regeneration](../../docs/ASSETS.md) and
[third-party notices](../../THIRD_PARTY.md). Keep the `licenses/` directory.

Edit shared resources here. `simu/assets` is a link, or a local copy maintained by the
workspace preparation tool. Do not delete generated C files as if they were build caches.
