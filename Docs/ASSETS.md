# 美术素材来源

## 玩家角色

- 当前选用 UE 5.8 自带的免费 `ACharacter` 作为第一人称玩家基础，不引入外部人物包。单人演示仅显示相机视角，不显示身体；胶囊负责碰撞和移动。
- 以后需要可见角色时，可从 UE 5.8 自带的免费第一人称模板人物资源开始挑选，再按联机视角需求导入网格与动画。当前不导入这些资源，避免为不可见身体增加包体、内存和动画开销。

## 地形草地

- 来源：[Quixel Megascans / Grass](https://www.fab.com/listings/2f4c8d27-9de0-43c4-ae85-1038b4eda16a)，Fab listing `2f4c8d27-9de0-43c4-ae85-1038b4eda16a`，Megascans asset `pe1jvwp0`。
- 用户通过 Epic Games Launcher 下载的 2K 纹理集；本地缓存路径：`C:\ProgramData\Epic\EpicGamesLauncher\VaultCache\FabLibrary\Grass-2f4c8d27\texture-set\mid\grass_pe1jvwp0_2k_extracted`。
- 导入项目的贴图：BaseColor、Normal、Roughness，保存在 `Content/Environment/Grass/`。
- 地形材质：`M_Grass_Landscape`，已分配给 `ZD_Base` 地图的 Landscape。
- 材质参数 `TileSizeCm` 默认 42，按素材标注的约 0.42 m 扫描范围设置。后续可调整平铺密度。
- 该素材是地表纹理集，只改变地面外观；立体草丛需要另选植物模型并单独布置。
