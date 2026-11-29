# ZERO DAY

第一人称单人末日生存建造游戏。玩家从空间站逃生舱坠落到有毒的地球，逐步建立可靠的生命维持和工业系统，将废墟中的空间改造成可居住基地。

## 当前状态

已基于本机 UE 5.8 的官方 C++ Blank 模板建立 `ZERO_DAY.uproject` 和单一游戏模块。当前是空白游戏工程，第一人称角色与游戏内容尚未加入。首个玩法目标见 [开发路线](Docs/ROADMAP.md)。

## 打开与编译

1. 在 Visual Studio Installer 中安装 **Game development with C++** 工作负载，并确认包含 MSVC C++ 工具链及 Windows 10/11 SDK。本机首次编译检测到 Win64 SDK 缺失。
2. 打开 `ZERO_DAY.uproject`；用 Visual Studio 或引擎 `Build.bat` 编译 `Development Editor | Win64`。
3. 运行 `git status`，确认 `Binaries/`、`Intermediate/`、`Saved/` 未被跟踪，再提交工程版本。

当前工程只是可扩展的起点；完成编译后，先加入第一人称角色和交互，再开始生命维持玩法。

## 文档

- [架构与模块边界](Docs/ARCHITECTURE.md)
- [首个可玩版本与验收](Docs/ROADMAP.md)
- [性能约束](Docs/PERFORMANCE.md)
- [美术素材来源](Docs/ASSETS.md)
