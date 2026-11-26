# Eclipse City — Setup & Build

> **Headless-environment note:** This project was authored on a Linux box with **no
> Unreal Engine installed**, so the steps below have **not** been executed here.
> They are the correct procedure for a machine with UE 5.4+ and Visual Studio /
> the platform toolchain.

## 1. Prerequisites
- **Unreal Engine 5.4+** (5.8 is the recommended upgrade target per the brief;
  evaluate before migrating — §1.1). Installed via Epic Games launcher.
- Windows 10/11 with Visual Studio 2022 (Game Development with C++ workload) **or**
  a Linux host with the UE clang toolchain (the engine's own compiler).
- ~120 GB free disk for engine + DerivedDataCache + a city world.

## 2. Open the project
1. Double-click `EclipseCity.uproject` (or right-click → *Generate Visual Studio
   project files* first).
2. The editor will prompt to rebuild the `EclipseCity` module — allow it.
3. Wait for shaders/derived data to compile on first open.

## 3. Compile
- **Editor:** Build → Compile (or Ctrl+Alt+F11). The `EclipseCityEditor` target
  builds the module so Blueprints can reference the C++ types.
- **Command line (Windows):**
  ```
  Engine/Build/BatchFiles/Build.bat EclipseCityEditor Win64 Development -Project="<path>/EclipseCity.uproject" -WaitMutex
  ```

## 4. Create the required editor assets (BLOCKED in headless env)
These are **not** created by the C++ alone — you must author them in-editor:

1. **Input assets** (`/Game/Input`): `IMC_EC_Default` plus `IA_Move, IA_Look,
   IA_Sprint, IA_Jump, IA_Interact, IA_EnterVehicle, IA_ExitVehicle, IA_Pause,
   IA_Map, IA_CameraMode, IA_Throttle, IA_Steer, IA_Brake, IA_Handbrake`.
   Fill `DA_InputConfig` (`UECInputConfig`) with these.
2. **GameMode Blueprint** `BP_ECGameMode` (child of `AECGameMode`): set
   `DefaultPlayerCharacterClass`, `DefaultVehicleClass`, `InputConfigAsset`.
3. **Player & Vehicle Blueprints:** child of `AECPlayerCharacter` with a skeletal
   mesh + Animation Blueprint (Motion Matching/IK Rig); child of `AECVehicleBase`
   with a Chaos-ready skeletal mesh, wheel BoneNames matching `EC_VehicleConfig`,
   and a `UStateTreeComponent` (for NPCs).
4. **Vehicle config data assets** (`UECVehicleConfig`) for Sedan/SportSedan/
   Hatchback/SUV/Van with real torque/transmission/suspension curves.
5. **World:** `Map_EclipseCity_VerticalSlice` — a World Partition map with the
   first district (§3.2), road network, lighting (Lumen), HLODs, and Data Layers.
6. **NPC data:** `UECNPCProfile` assets + `UECDialogueTree` assets; register the
   trees with `UECDialogueSubsystem` at startup.
7. **Missions:** `UEC_MissionData` assets for "Echoes at the Waterfront" and
   register them with `UEC_MissionManagerSubsystem`.

## 5. Run
Press **Play** in the editor, or package a Windows build (§22.7) via
*Platforms → Windows → Package Project*.
