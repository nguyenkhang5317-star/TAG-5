# Eclipse City — Architecture (§18)

## Module
Single runtime module **EclipseCity** (`Source/EclipseCity/`). `EclipseCity.Build.cs`
declares only modules we are confident exist in UE 5.4+. Plugins enabled in
`EclipseCity.uproject` (Enhanced Input, Chaos Vehicles, Mass, StateTree, Smart
Objects, Niagara, MetaSounds, PCG, Geometry Collection, ControlRig, Motion Warping).

## C++ layout (matches §18.1 suggestions)
```
Core/        ECGameMode, ECGameState, ECPlayerController, ECPlayerCharacter,
             ECEclipseGameInstance
Player/      ECInputConfig (Lyra-style input data asset)
Vehicles/    ECVehicleConfig (data), ECVehicleBase (Chaos pawn), ECVehicleController (AI)
NPC/         ECNPCProfile (data), ECNPCMemoryComponent, ECNPCCharacter,
             ECNPCController (StateTree + Perception), ECScheduleTypes
Crowd/       ECMassCrowdTypes (fragments), ECCrowdSubsystem
Traffic/     ECTrafficTypes, ECTrafficSubsystem
World/       ECWorldTimeSubsystem, ECWeatherSubsystem, ECWorldSimulationSubsystem
Interaction/ ECInteractionInterface (native), ECInteractionComponent
Missions/    ECMissionTypes, ECMissionData (data), ECMissionComponent,
             ECMissionManagerSubsystem
Story/       ECStoryFlagsSubsystem
Dialogue/    ECDialogueTypes (data), ECDialogueSubsystem
Save/        ECSaveGame (USaveGame), ECSaveSubsystem
Utilities/   ECLogging, ECTags (Gameplay Tag helpers + native registration)
```

## Responsibilities (no dumping, §1.5)
- **GameMode:** wires classes, starts world subsystems, spawns initial vehicle.
- **PlayerController:** Enhanced Input ownership + pause/map toggles + possession hand-off.
- **PlayerCharacter:** movement/camera/interaction shell (mesh/anim in BP).
- **Subsystems:** World/GameInstance scoped; single source of truth per concern
  (time, weather, simulation, missions, story flags, dialogue, save, traffic, crowd).
- **Components:** per-actor concerns (interaction, memory, mission tracker).
- **Data Assets:** tuning/profile/content (vehicles, NPCs, missions, dialogue).

## Data flow
World clock → drives schedules, traffic density, lighting. Story flags ← choices &
mission completion, consumed by dialogue availability & narrative. Save subsystem
snapshots time/weather/story/mission into `UECSaveGame`.

## Conventions
- `ECLIPSECITY_API` for public types; subsystems use `DECLARE_DYNAMIC_MULTICAST_DELEGATE`
  for UI binding.
- Native gameplay tags registered in `ECTags.cpp` (mirrored in `DefaultGame.ini`).
- No monolithic classes; logic is modular & data-driven (§1.3, §0.2).
