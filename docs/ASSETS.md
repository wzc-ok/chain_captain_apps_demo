# Local asset preparation

[English](ASSETS.md) | [简体中文](ASSETS.zh-CN.md)

The inherited Cat screensaver uses **2D Pixel Art Cat Sprites** by Elthen's Pixel Art Shop.
Obtain `Cat Sprite Sheet.png` from the [creator's asset page](https://elthen.itch.io/2d-pixel-art-cat-sprites)
under the applicable [license](https://www.patreon.com/elthen/posts/licensing-27430241).
The source sheet, extracted frames and generated pixel arrays are not redistributed here.
This is a required preparation step for both build targets, even when using only the two added apps.

## Prepare the workspace

From the repository root, create a dedicated Python environment:

```sh
python -m venv .venv
```

Activate it with `source .venv/bin/activate` on Linux/WSL, or `.venv\Scripts\Activate.ps1`
in Windows PowerShell. Install Pillow and provide the path to your locally acquired sheet
(replace the example path):

```sh
python -m pip install Pillow==12.2.0
python tools/prepare_workspace.py --cat-sheet "PATH/TO/Cat Sprite Sheet.png"
```

The script checks the sheet's dimensions and decoded pixel hash, creates 78 cropped/mirrored
frames with the original green transparency key, and invokes the retained converter to create
the corresponding C resources. It does not download artwork, change application code, or
regenerate unrelated fonts and icons. Unsupported sheet versions fail with an explanation.

It then restores `simu/apps → ../main/apps` and `simu/assets → ../main/assets`. On systems
without symlink permission, it makes local copies instead. After changing shared source or
assets on such a system, synchronize those copies by running:

```sh
python tools/prepare_workspace.py
```

This also handles ZIP extraction and Windows checkouts that contain link text instead of
real links. Do not edit the fallback copies; edit `main/apps` and `main/assets`.

Locally restored artwork and generated Cat resources are ignored by Git. Keep them out of
source archives as well. The setup tool does not grant redistribution rights. See the retained
[asset notice](../main/assets/licenses/Elthen-Cat-Sprites.txt) and [third-party overview](../THIRD_PARTY.md).

## Regenerating other resources

The full resource manifest and conversion tools are retained. After fetching firmware dependencies
and preparing the Cat resources, full regeneration additionally needs the packages in
`main/assets/requirements.txt`, Node.js with `lv_font_conv@1.5.3`, and Cairo support for SVG conversion.
From the repository root:

```sh
python -m pip install -r main/assets/requirements.txt
npm install --global lv_font_conv@1.5.3
python main/assets/generate_assets.py --check
```

Omit `--check` only when intentionally regenerating resources. Normal builds use committed
non-Cat C resources and the locally prepared Cat resources; full conversion is not required.
