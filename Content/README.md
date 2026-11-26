# Eclipse City — Content/ Layout (editor-authored assets)

This folder holds **Unreal Editor assets** (`.uasset`). They **cannot be created in
the headless build environment** and are marked **BLOCKED** in `docs/STATUS.md`. The
C++ code in `../Source/EclipseCity` references them by path/asset; create them in-editor
following `docs/SETUP.md`.

```
Content/
  Characters/
    Hero/                 Theo Vance skeletal mesh + AnimBP (Motion Matching / IK Rig)
    NPCs/                 Important NPCs (MetaHuman where appropriate) + AnimBPs
    PedestrianLODs/       Mass crowd archetype meshes/material variants
  Vehicles/
    Sedan/ SportSedan/ Hatchback/ SUV/ Van/
                          Skeletal meshes + physics assets + wheel Blueprints
  Environment/
    Modular/              Facades, floors, windows, doors, roofs, balconies, trim
    Props/                Chairs, containers, barriers (Chaos-destructible where set)
    Landmarks/            Quay Pavilion interior/exterior
  Materials/
    Master/               PBR master materials (asphalt/concrete/glass/metal/...)
    Instances/            Parameterized material instances
  Textures/               Source textures (PBR sets)
  Meshes/                 Static meshes (Nanite-enabled where suitable)
  Animations/             Montages, blend spaces, IK/Control Rig assets
  Blueprints/
    BP_ECGameMode         (child of AECGameMode; sets default classes)
    BP_ECPlayerCharacter  (child of AECPlayerCharacter; mesh + AnimBP)
    BP_ECVehicle_*        (children of AECVehicleBase)
    BP_ECNPC_*            (children of AECNPCCharacter + StateTreeComponent)
    UI/                   UMG widgets (menu, HUD, map, dialogue)
  Data/
    DA_InputConfig        (UECInputConfig)
    Vehicles/             DA_Vehicle_* (UECVehicleConfig)
    NPCs/                 DA_NPC_* (UECNPCProfile)
    Missions/             DA_Mission_* (UEC_MissionData)
    Dialogue/             DA_Dialogue_* (UECDialogueTree)
  Maps/
    Map_EclipseCity_VerticalSlice   (World Partition, Data Layers, HLODs)
  Audio/
    MetaSounds/           Engine/ambience/UI/Music MetaSound graphs
  VFX/
    Niagara/              Rain, dust, splashes, impacts
  Cinematics/
    LevelSequences/       Intro + story beats
  PCG/                    Procedural placement graphs
```

All assets must be **original or properly licensed** (§20). No copyrighted third-party
content without permission.
