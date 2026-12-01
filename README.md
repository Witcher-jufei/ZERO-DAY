# ZERO DAY

第一人称单人末日生存建造游戏。玩家从空间站逃生舱坠落到有毒的地球，逐步建立可靠的生命维持和工业系统，将废墟中的空间改造成可居住基地。

## 当前状态

已基于本机 UE 5.8 的官方 C++ Blank 模板建立工程。`ZD_Base` 地图使用 Quixel Megascans Grass 地表材质。游戏模块 `ZERO_DAY` 使用独立的 `ZDCharacter` 模块中的第一人称角色，支持 WASD 移动、鼠标视角、空格跳跃和按住 Shift 奔跑。角色使用 UE 模板 Manny 人物模型及分别对应走路、奔跑的动画。首个玩法目标见 [开发路线](Docs/ROADMAP.md)。

## 打开与编译

1. 本机已在 `D:\SoftWare\UE5BuildTools\VS2026` 安装 MSVC 工具链，在 `D:\Windows Kits\10` 安装 Windows SDK；其他机器需自行安装兼容工具链与 SDK。
2. 打开 `ZERO_DAY.uproject`；用引擎 `Build.bat` 编译 `Development Editor | Win64`。本机已验证该配置编译成功。
3. 在 `ZD_Base` 地图点击“播放”，从 PlayerStart 以第一人称进入；按 WASD 移动、鼠标转向、空格跳跃，按住 Shift 奔跑；向下看可看到人物手臂和腿。

当前角色有基础待机、走路和奔跑动作，没有装备或交互。以后增加联机前，需要补充远端角色动画、服务端权限与状态同步。

## 文档

- [架构与模块边界](Docs/ARCHITECTURE.md)
- [首个可玩版本与验收](Docs/ROADMAP.md)
- [性能约束](Docs/PERFORMANCE.md)
- [美术素材来源](Docs/ASSETS.md)
