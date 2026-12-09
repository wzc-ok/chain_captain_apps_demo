# 共用资源

[English](README.md) | [简体中文](README.zh-CN.md)

此目录是固件和模拟器的共用资源源目录。资源由 `manifest.json` 声明，生成的描述符位于
`res_c/`，并配套 `assets.h` 和 `assets.cmake`。非猫咪的生成资源随仓库提供，
普通构建无需执行完整转换。

猫咪素材及生成的数组必须在构建前本地准备。详见[素材准备与重新生成](../../docs/ASSETS.zh-CN.md)
及[第三方说明](../../THIRD_PARTY.zh-CN.md)，请保留 `licenses/` 目录。

共用资源应在此修改。`simu/assets` 是链接，或由工作区准备工具维护的本地副本。
生成的 C 文件不属于编译缓存，不应随意删除。
