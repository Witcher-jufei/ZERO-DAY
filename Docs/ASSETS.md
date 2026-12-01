# 美术素材来源

## 玩家角色

- 当前选用 UE 5.8 自带的免费 `ACharacter` 作为第一人称玩家基础，不引入外部人物包。胶囊负责碰撞和移动；手臂、手、腿用 `/Engine/BasicShapes` 中的 Cylinder 和 Sphere 做本地可见灰盒形状，不复制资源到项目。
- 灰盒四肢没有关节或步行动画，奔跑时也不会摆动。以后制作正式外观和联机角色时，再导入人物网格与动画，并分别处理本地视角和其他玩家看到的身体。

## 地形草地

- 来源：[Quixel Megascans / Grass](https://www.fab.com/listings/2f4c8d27-9de0-43c4-ae85-1038b4eda16a)，Fab listing `2f4c8d27-9de0-43c4-ae85-1038b4eda16a`，Megascans asset `pe1jvwp0`。
- 用户通过 Epic Games Launcher 下载的 2K 纹理集；本地缓存路径：`C:\ProgramData\Epic\EpicGamesLauncher\VaultCache\FabLibrary\Grass-2f4c8d27\texture-set\mid\grass_pe1jvwp0_2k_extracted`。
- 导入项目的贴图：BaseColor、Normal、Roughness，保存在 `Content/Environment/Grass/`。
- 地形材质：`M_Grass_Landscape`，已分配给 `ZD_Base` 地图的 Landscape。
- 材质参数 `TileSizeCm` 默认 42，按素材标注的约 0.42 m 扫描范围设置。后续可调整平铺密度。
- 该素材是地表纹理集，只改变地面外观；立体草丛需要另选植物模型并单独布置。
