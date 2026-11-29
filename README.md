# ZERO DAY

第一人称单人末日生存建造游戏。玩家从空间站逃生舱坠落到有毒的地球，逐步建立可靠的生命维持和工业系统，将废墟中的空间改造成可居住基地。

## 当前状态

已基于本机 UE 5.8 的官方 C++ Blank 模板建立工程。`ZD_Base` 地图使用 Quixel Megascans Grass 地表材质。游戏模块 `ZERO_DAY` 使用独立的 `ZDCharacter` 模块中的无网格第一人称角色，支持 WASD 移动、鼠标视角和空格跳跃。首个玩法目标见 [开发路线](Docs/ROADMAP.md)。

## 打开与编译

1. 在 Visual Studio Installer 中安装 **Game development with C++** 工作负载，并确认包含 MSVC C++ 工具链及 Windows 10/11 SDK。本机首次编译检测到 Win64 SDK 缺失。
2. 打开 `ZERO_DAY.uproject`；用 Visual Studio 或引擎 `Build.bat` 编译 `Development Editor | Win64`。
3. 在 `ZD_Base` 地图点击“播放”，从 PlayerStart 以第一人称进入；按 WASD 移动、鼠标转向、空格跳跃。

当前角色无可见身体、装备或交互，仅用于最小移动演示。以后增加联机前，需要补充远端角色模型、动画、服务端权限与状态同步。

## 文档

- [架构与模块边界](Docs/ARCHITECTURE.md)
- [首个可玩版本与验收](Docs/ROADMAP.md)
- [性能约束](Docs/PERFORMANCE.md)
- [美术素材来源](Docs/ASSETS.md)
