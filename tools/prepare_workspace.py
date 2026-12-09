#!/usr/bin/env python3
"""Prepare locally acquired cat assets and simulator paths. No network access."""
# SPDX-License-Identifier: MIT
from __future__ import annotations

import argparse
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import shutil
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
ASSETS = ROOT / 'main/assets'


def restore_cat(sheet_path: Path) -> None:
    from PIL import Image, ImageOps

    if not hasattr(Image.Image, 'get_flattened_data'):
        raise ValueError('Install the required Pillow version in your Python environment: python -m pip install Pillow==12.2.0')
    recipe = json.loads((ROOT / 'tools/cat_frames.json').read_text(encoding='utf-8'))
    with Image.open(sheet_path) as source:
        sheet = source.convert('RGBA')
    if list(sheet.size) != recipe['sheet_size'] or hashlib.sha256(sheet.tobytes()).hexdigest() != recipe['sheet_pixel_sha256']:
        raise ValueError('Unsupported sprite sheet. Use the original Cat Sprite Sheet.png from the linked creator page.')

    spec = importlib.util.spec_from_file_location('chain_asset_generator', ASSETS / 'generate_assets.py')
    generator = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = generator
    spec.loader.exec_module(generator)
    with tempfile.TemporaryDirectory(prefix='chain-cat-') as tmp:
        staging = Path(tmp)
        outputs = []
        for name, frame in recipe['frames'].items():
            crop = sheet.crop(frame['box'])
            bg = Image.new('RGBA', crop.size, (0, 255, 0, 255))
            bg.alpha_composite(crop)
            im = (ImageOps.mirror(bg) if frame['mirror'] else bg).convert('RGB')
            if hashlib.sha256(im.tobytes()).hexdigest() != frame['pixel_sha256']:
                raise ValueError(f'Frame verification failed: {name}')
            png = staging / name
            im.save(png)
            symbol = 'image_cat_' + Path(name).stem
            asset = generator.ImageAsset(png, name, symbol, 'GFX_RGB565_SWAPPED', None, None, 1)
            try:
                code = generator._generate_gfx_image(asset, staging)
            except generator.AssetError as exc:
                raise ValueError(str(exc)) from exc
            cfile = staging / (symbol + '.c')
            cfile.write_text(code, encoding='utf-8', newline='\n')
            outputs.extend([(png, ASSETS / 'images/screensaver/frames' / name), (cfile, ASSETS / 'res_c' / cfile.name)])
        # Validate the complete conversion before writing any workspace resources.
        for src, dst in outputs:
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, dst)
        dst = ASSETS / 'images/screensaver/Cat Sprite Sheet.png'
        if sheet_path.resolve() != dst.resolve():
            shutil.copyfile(sheet_path, dst)
    print(f'Restored {len(recipe["frames"])} local frames and C resources.')


def prepare_links() -> None:
    for name in ('apps', 'assets'):
        link = ROOT / 'simu' / name
        target = ROOT / 'main' / name
        relative = '../main/' + name
        if link.is_symlink():
            if link.resolve() != target.resolve():
                raise ValueError(f'Unexpected simulator symlink: {link}')
            continue
        marker = ROOT / 'simu' / ('.prepared-' + name)
        if link.is_file():
            if link.read_text(encoding='utf-8').strip() != relative:
                raise ValueError(f'Refusing to replace an unexpected file: {link}')
            link.unlink()
        if not link.exists():
            try:
                os.symlink(relative, link, target_is_directory=True)
                print(f'Created simulator link: {name}')
                continue
            except OSError:
                # Windows may not permit symlinks. Mark only directories owned by this tool.
                link.mkdir()
                marker.write_text('prepare_workspace.py\n', encoding='utf-8')
        if not link.is_dir() or not marker.is_file() or marker.read_text(encoding='utf-8') != 'prepare_workspace.py\n':
            raise ValueError(f'Refusing to overwrite an unmanaged simulator directory: {link}')
        shutil.copytree(target, link, dirs_exist_ok=True, ignore=shutil.ignore_patterns('__pycache__', '*.pyc', '.venv'))
        print(f'Synchronized simulator copy: {name}; rerun after source or asset changes.')


def check_resources() -> None:
    recipe = json.loads((ROOT / 'tools/cat_frames.json').read_text(encoding='utf-8'))
    missing = []
    for name in recipe['frames']:
        for p in (ASSETS / 'images/screensaver/frames' / name, ASSETS / 'res_c' / ('image_cat_' + Path(name).stem + '.c')):
            if not p.is_file():
                missing.append(p)
    if missing:
        raise ValueError('Cat resources are not prepared. See docs/ASSETS.md and supply --cat-sheet with your locally acquired sprite sheet.')


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--cat-sheet', type=Path, help='Original, locally acquired Cat Sprite Sheet.png')
    args = parser.parse_args()
    try:
        if args.cat_sheet:
            restore_cat(args.cat_sheet)
        check_resources()
        prepare_links()
    except (OSError, ValueError, ImportError) as exc:
        print(f'Workspace preparation failed: {exc}', file=sys.stderr)
        return 2
    print('Workspace resources and simulator paths are ready.')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
