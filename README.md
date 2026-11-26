# ECLIPSE CITY — Original Open-World Action Adventure (Unreal Engine 5)

> A grounded, cinematic urban mystery set in **Eclipse City**, a fictional coastal
> metropolis defined by the tension between a gleaming waterfront redevelopment
> ("Meridian Quay") and the older neighborhoods it threatens to erase.

This repository is the **C++ project source tree** for Eclipse City. It is the
real, modular foundation described in the project Master Prompt (a complete
game-design + UE5 architecture specification). It is intended to be opened in
**Unreal Engine 5.4+** (5.8 recommended as an upgrade target per the brief, to be
evaluated before migration per §1.1).

## ⚠️ Build/Verification Status (read first)

This source was authored in a **headless Linux sandbox with no Unreal Engine
installed** (no Epic launcher, no GPU, no clang/.NET toolchain). Therefore:

- ✅ **Verified by authoring/review:** All C++ source, `.Build.cs`/`.Target.cs`,
  `.uproject`, and `Config/*.ini` files are written to standard UE 5.4 APIs.
- ❌ **NOT compiled or run here:** There is no engine in this environment, so
  this project has **not** been compiled, launched, or packaged in-sandbox.
- 🚧 **EDITOR-ONLY ASSETS ARE BLOCKED:** `.uasset` Blueprints, Materials,
  Skeletal Meshes, Animations, Maps/Levels, PCG graphs, HLODs, MetaHumans, and
  the packaged Windows build **cannot be created or verified without the Unreal
  Editor**. They are documented with exact steps in `docs/` and marked
  **BLOCKED** in `docs/STATUS.md`. We do **not** claim they exist.

Open the project in UE 5.4+ and follow `docs/SETUP.md` to compile and build the
vertical slice.

## Project layout

```
EclipseCity.uproject
Config/                 DefaultEngine/Game/Input/Editor .ini (Lumen, Nanite, VSM, plugins, Enhanced Input)
Source/EclipseCity/
  Core/                GameMode, GameState, PlayerController, PlayerCharacter, GameInstance
  Player/              Enhanced Input config, camera
  Vehicles/            EC_VehicleBase, EC_VehicleController, EC_VehicleConfig (data asset)
  NPC/                 EC_NPCCharacter, EC_NPCController, EC_NPCProfile, EC_NPCMemoryComponent, schedule/emotion types
  Crowd/               Mass Entity configuration (design + headers)
  Traffic/             EC_TrafficSubsystem, road-graph + traffic types
  World/               EC_WorldTimeSubsystem, EC_WeatherSubsystem, EC_WorldSimulationSubsystem
  Interaction/         EC_InteractionInterface (native), EC_InteractionComponent
  Missions/            EC_MissionComponent, EC_MissionData (data asset), EC_MissionManagerSubsystem
  Story/               EC_StoryFlagsSubsystem
  Dialogue/            EC_DialogueSubsystem, dialogue types
  Save/                EC_SaveGame, EC_SaveSubsystem
  UI/                  UI statics / interface helpers
  Utilities/           Logging categories, Gameplay Tag helpers, macros
Content/               (created in-editor) Characters/Vehicles/Environment/... per §18
docs/                  Design, SETUP, STATUS (honest system status), QA plan
```

## Quick start

1. Install **Unreal Engine 5.4+** via the Epic Games launcher.
2. Open `EclipseCity.uproject` (associate `.uproject` with the engine).
3. Let the engine compile the `EclipseCity` C++ module.
4. Follow `docs/SETUP.md` to create the required Data Assets, the first district
   map (`Map_EclipseCity_VerticalSlice`), and the player pawn/controller
   Blueprints referenced by `ECGameMode`.
5. Press Play.

## License & originality

Eclipse City is an **original** work. All characters, locations, vehicles, story,
and art direction are original. No third-party copyrighted assets are bundled;
third-party/Fab assets must be licensed before import (§20.2).
