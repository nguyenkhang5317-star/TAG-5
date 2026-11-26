# Eclipse City — Development Roadmap (per §21)

Mapped to the brief's 10 phases. Status reflects the **C++ source authored in this
repository** plus **editor assets still required**.

| Phase | Goal | C++ status | Editor assets |
|---|---|---|---|
| 1. Foundation | Project/plugins/C++/input/player | **DONE** (uproject, Build/Target, Enhanced Input, GameMode/State/Controller/Character, GameInstance) | BP_ECGameMode, BP_ECPlayerCharacter, IMC/IA — BLOCKED |
| 2. Player & Animation | Locomotion/IK/camera/interaction | **DONE** (movement shell, camera modes, interaction component+interface) | Skeletal mesh, AnimBP (Motion Matching/IK), MetaHuman — BLOCKED |
| 3. Vehicle Simulation | Chaos vehicles, 2+ archetypes | **DONE** (ECVehicleConfig, ECVehicleBase, ECVehicleController, entry/exit) | Vehicle meshes, wheels, audio, config data assets — BLOCKED |
| 4. City Environment | First district, roads, lighting | DESIGN + config (Lumen/Nanite/VSM on) | Map, modular meshes, materials, landmark — BLOCKED |
| 5. NPC Intelligence | Profiles/schedules/perception/StateTree/memory/Mass | **DONE** (profile, memory, character, controller, schedule/emotion types, crowd fragments) | StateTree assets, perception wiring, MetaHuman — BLOCKED |
| 6. Traffic & City Sim | Road graph, signals, density | **DONE** (traffic subsystem + types; weather/time-driven density) | Road graph data, far-traffic Mass — BLOCKED |
| 7. Story & Missions | Protagonist/cast/dialogue/mission states/choice | **DONE** (mission data/manager/component, dialogue subsystem, story flags, "Echoes at the Waterfront" design) | Dialogue trees, mission data assets, Level Sequences — BLOCKED |
| 8. World Systems | Day-night, weather, Data Layers, interiors | **DONE** (time/weather/sim subsystems; Data Layer config design) | Data Layer setup, interiors, ambient events — BLOCKED |
| 9. Graphics Polish | Materials/lighting/VFX/cinematics | DESIGN (renderer settings on) | Master materials, Niagara, cinematic tuning — BLOCKED |
| 10. Optimization & Release | HLOD, profiling, packaging | DESIGN (scability tiers in code/config) | HLODs, Insights profiling, shipping build — BLOCKED |

**To reach a playable vertical slice:** complete the Phase-1..7 **BLOCKED** editor
assets above, then run `docs/QA_PLAN.md`. No C++ rewrite is required for that — the
framework is in place.
