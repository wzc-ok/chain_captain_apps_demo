# 本地素材准备

[English](ASSETS.md) | [简体中文](ASSETS.zh-CN.md)

继承的 Cat 屏保使用 Elthen's Pixel Art Shop 的 **2D Pixel Art Cat Sprites**。
请依适用的[许可](https://www.patreon.com/elthen/posts/licensing-27430241)，从
[作者素材页](https://elthen.itch.io/2d-pixel-art-cat-sprites)取得 `Cat Sprite Sheet.png`。
本仓库不再分发原图集、拆分帧或生成的像素数组。两个构建目标都必须完成此准备，
即使只使用新增的两个应用。

## 准备工作区

从仓库根目录执行，创建独立 Python 环境：

```sh
python -m venv .venv
```

Linux／WSL 使用 `source .venv/bin/activate` 激活，Windows PowerShell 使用
`.venv\Scripts\Activate.ps1` 激活。随后安装 Pillow，并提供本地取得的图集路径
（替换示例路径）：

```sh
python -m pip install Pillow==12.2.0
python tools/prepare_workspace.py --cat-sheet "PATH/TO/Cat Sprite Sheet.png"
```

脚本核对图集尺寸和解码后的像素哈希，以原有绿色透明色键生成 78 张裁切／翻转帧，
再调用保留的转换器生成对应 C 资源。脚本不会下载素材、修改应用代码或重新生成无关字体和图标。
不支持的图集版本会报告原因并退出。

随后恢复 `simu/apps → ../main/apps` 和 `simu/assets → ../main/assets`。
系统没有符号链接权限时，会改为创建本地副本。在这类系统上修改共用源码或素材后，请运行：

```sh
python tools/prepare_workspace.py
```

此步骤也适用于 ZIP 解压和将链接检出为文本文件的 Windows 环境。
不要直接修改模拟器副本，应修改 `main/apps` 和 `main/assets` 后同步。

本地恢复的素材及生成的猫咪 C 资源已加入 Git 忽略规则，制作源码压缩包时也应排除。
准备工具不授予素材再分发权，详见保留的[素材声明](../main/assets/licenses/Elthen-Cat-Sprites.txt)
和[第三方说明](../THIRD_PARTY.zh-CN.md)。

## 重新生成其他资源

完整资源清单和转换工具予以保留。获取固件依赖并准备好猫咪素材后，完整转换还需要
`main/assets/requirements.txt` 中的依赖、安装 `lv_font_conv@1.5.3` 的 Node.js 环境，
以及用于 SVG 转换的 Cairo 支持。从仓库根目录执行：

```sh
python -m pip install -r main/assets/requirements.txt
npm install --global lv_font_conv@1.5.3
python main/assets/generate_assets.py --check
```

只有需要重新生成资源时才去掉 `--check`。普通构建使用仓库附带的非猫咪 C 资源与本地准备的
猫咪 C 资源，不需要执行完整转换。
