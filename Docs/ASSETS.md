# 美术素材来源

## 玩家角色

- 当前人物使用 UE 5.8 第一人称模板提供的 Manny 网格、骨骼及无武器 `BS_Idle_Walk_Run` 动画资源，来源于本机 `Templates/TemplateResources/High/Characters/Content/Mannequins`。为保留资源引用路径和依赖，迁入 `Content/Characters/Mannequins/` 的 41 个资源约 87 MiB。第一人称姿态复制与近景调整使用模板 `ABP_FP_Copy`、`CtrlRig_FPWarp`，迁入 `Content/FirstPerson/Anims/`。
- 屏幕前方视角不固定显示双手；向下看可见真实手臂和腿。步行、奔跑分别使用 BlendSpace 的走路和慢跑采样，角色移动速度仍为 450/750 cm/s。当前没有专门的第一人称持物动作，也没有联机角色同步。

## 地形草地

- 来源：[Quixel Megascans / Grass](https://www.fab.com/listings/2f4c8d27-9de0-43c4-ae85-1038b4eda16a)，Fab listing `2f4c8d27-9de0-43c4-ae85-1038b4eda16a`，Megascans asset `pe1jvwp0`。
- 用户通过 Epic Games Launcher 下载的 2K 纹理集；本地缓存路径：`C:\ProgramData\Epic\EpicGamesLauncher\VaultCache\FabLibrary\Grass-2f4c8d27\texture-set\mid\grass_pe1jvwp0_2k_extracted`。
- 导入项目的贴图：BaseColor、Normal、Roughness，保存在 `Content/Environment/Grass/`。
- 地形材质：`M_Grass_Landscape`，已分配给 `ZD_Base` 地图的 Landscape。
- 材质参数 `TileSizeCm` 默认 42，按素材标注的约 0.42 m 扫描范围设置。后续可调整平铺密度。
- 该素材是地表纹理集，只改变地面外观；立体草丛需要另选植物模型并单独布置。
