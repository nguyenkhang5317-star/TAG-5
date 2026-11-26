# Eclipse City — System Status (honest)

**Legend:** `DESIGN` (spec only) · `PROTOTYPE` (partial, needs editor wiring) ·
`IMPLEMENTED` (code/assets written) · `TESTED` (verified by run) ·
`OPTIMIZED` (profiled) · `BLOCKED` (cannot produce without the editor/engine).

> **Global caveat:** No Unreal Engine was available in the authoring environment,
> so **nothing was compiled, launched, or packaged here.** All C++ is written to
> standard UE 5.4 APIs but is **UNVERIFIED by a build** (status shown as
> IMPLEMENTED-pending-compile). We do **not** claim any `.uasset`, Blueprint,
> Material, Mesh, Map, MetaHuman, PCG graph, HLOD, or packaged build exists.

| System | Status | Notes |
|---|---|---|
| `.uproject` / `Build.cs` / `Targets` | IMPLEMENTED (pending compile) | Standard UE5 module; deps chosen conservatively. |
| `Config/*.ini` (Lumen/Nanite/VSM, plugins, Enhanced Input, tags) | IMPLEMENTED (pending run) | Not validated by an engine run. |
| GameMode / GameState / GameInstance | IMPLEMENTED (pending compile) | Thin, per §1.5. |
| PlayerController (Enhanced Input) | IMPLEMENTED (pending compile) | Mapping context kept across possession. |
| PlayerCharacter (move/camera/interact) | IMPLEMENTED (pending compile) | Mesh/anim are editor assets (BLOCKED). |
| Interaction framework (interface + component) | IMPLEMENTED (pending compile) | Overlap scan, prompt, execute. |
| Vehicles: `EC_VehicleConfig` data asset | IMPLEMENTED (pending compile) | Applies to `UWheeledVehicleMovementComponent4W`. |
| Vehicles: `EC_VehicleBase` (Chaos) | IMPLEMENTED (pending compile) | Real physics; entry/exit possession round-trip. |
| Vehicles: `EC_VehicleController` (AI) | IMPLEMENTED (pending compile) | Waypoint steering for traffic/NPC driving. |
| Vehicle Meshes / wheels / audio / MetaSounds | BLOCKED | Editor/Maya/DAW assets required. |
| NPC: `ECNPCProfile` | IMPLEMENTED (pending compile) | Data asset. |
| NPC: `ECNPCMemoryComponent` (bounded memory) | IMPLEMENTED (pending compile) | Short/long-term + relationships + decay. |
| NPC: `ECNPCCharacter` + `ECNPCController` (StateTree + Perception) | IMPLEMENTED (pending compile) | StateTree/perception assets BLOCKED. |
| Crowd: Mass fragments + `ECCrowdSubsystem` | PROTOTYPE | Fragments written; Mass config/spawner BLOCKED. |
| World: Time / Weather / Simulation subsystems | IMPLEMENTED (pending compile) | Tick-based clock, wetness→grip, district tracking. |
| Traffic subsystem (road graph, density) | IMPLEMENTED (pending compile) | Near-vehicle pool + despawn; far tier via Mass. |
| Missions: `ECMissionData` + manager + component | IMPLEMENTED (pending compile) | Full state machine (Locked→…→Completed/Failed). |
| Dialogue subsystem + tree asset | IMPLEMENTED (pending compile) | Choices set story flags; lines/faces BLOCKED. |
| Story Flags subsystem | IMPLEMENTED (pending compile) | GameplayTag-backed; saveable. |
| Save/Load (`ECSaveGame`/`ECSaveSubsystem`) | IMPLEMENTED (pending compile) | Versioned; handles missing/corrupt. |
| World Partition / Data Layers / HLOD | DESIGN + config | Config present; actual streaming layout BLOCKED. |
| Materials (PBR master + instances) | BLOCKED | Author in-editor (§5.5). |
| Lighting / Lumen / VSM tuning | DESIGN | Config enabled; scene-specific tuning BLOCKED. |
| MetaHuman characters | BLOCKED | Requires MetaHuman plugin + capture. |
| Vertical-slice Map | BLOCKED | Must be built in-editor (§3.2). |
| UI (UMG menus, HUD, map, dialogue) | BLOCKED | Code hooks exist; widgets authored in-editor. |
| Cinematics (Level Sequences) | BLOCKED | Author in-editor (§12.7). |
| **Compilation (editor/shipping)** | BLOCKED | No engine in sandbox. |
| **In-editor playtest / QA** | BLOCKED | See QA_PLAN.md (executable once engine present). |
| **Windows packaged build** | BLOCKED | Depends on above. |
