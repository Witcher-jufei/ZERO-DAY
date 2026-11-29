# ZERO DAY

第一人称单人末日生存建造游戏。玩家从空间站逃生舱坠落到有毒的地球，逐步建立可靠的生命维持和工业系统，将废墟中的空间改造成可居住基地。

## 当前状态

工程规范已建立；UE 项目尚未生成。首个目标是完成一块小地图上的可玩闭环，详见 [开发路线](Docs/ROADMAP.md)。

## 创建 UE 工程

1. 使用本机已安装的 UE 5.8，在项目浏览器选择 **Games → First Person → C++ → Desktop**，先用默认基础变体，不选射击或恐怖变体。
2. 项目名填 `ZERO_DAY`，先创建到临时目录。确认模板能打开后，将 `ZERO_DAY.uproject`、`Config/`、`Content/`、`Source/` 及引擎生成的其他必要项目文件复制到本仓库根目录 `D:\Project\zeroday`，避免出现 `zeroday/ZERO_DAY/` 嵌套目录。
3. 首次打开并在编辑器中运行第一人称模板；用 Visual Studio 编译 `Development Editor | Win64`。
4. 运行 `git status`，确认 `Binaries/`、`Intermediate/`、`Saved/` 未被跟踪，再提交初始版本。

不要在未确定 UE 版本前手写 `.uproject` 或模板代码。引擎生成的项目文件是后续 C++ 工作的基准。

## 文档

- [架构与模块边界](Docs/ARCHITECTURE.md)
- [首个可玩版本与验收](Docs/ROADMAP.md)
- [性能约束](Docs/PERFORMANCE.md)
