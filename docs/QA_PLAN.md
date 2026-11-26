# Eclipse City — QA & Validation Plan (§22)

> This plan is **executable once an engine is present**. In the headless authoring
> environment it is **written but not run** → all in-engine items are currently
> **BLOCKED** (see STATUS.md).

## 22.1 Physics
- [ ] Character collision & ground detection on slopes/stairs.
- [ ] Static & dynamic object resting stability; no jitter/tunneling.
- [ ] Vehicle collision response, weight transfer, suspension settle.
- [ ] Physical-material response per surface.

## 22.2 Vehicles
- [ ] Steering / acceleration / braking / reverse.
- [ ] Suspension travel, wheel contact, no excessive bounce.
- [ ] Handling differs per archetype (hatchback ≠ SUV).
- [ ] Surface-dependent grip (dry/wet/gravel/dirt/grass).
- [ ] Entry/exit possession round-trip; no enter-through-wall.

## 22.3 NPCs
- [ ] Schedule execution over a full day cycle.
- [ ] Navigation + Smart Object reservations (sit/wait/shop).
- [ ] AI Perception (sight/hearing) reacts only to perceived stimuli.
- [ ] Emotional state transitions; memory decay & persistence.
- [ ] Relationships influence dialogue availability.
- [ ] Mass crowd renders/LODs without per-pedestrian heavy AI.

## 22.4 World
- [ ] World Partition streaming across cells at speed; no lost gameplay objects.
- [ ] Data Layer changes (day/night, construction) swap cleanly.
- [ ] HLOD transitions: no popping/material mismatch.
- [ ] Weather transitions smooth; traffic/pedestrian density varies by time/district.

## 22.5 Graphics
- [ ] Lumen GI/reflections consistent interior↔exterior.
- [ ] Virtual Shadow Maps: building/character/vehicle/foliage.
- [ ] Nanite suitability check (no unsuitable assets).
- [ ] Niagara particle counts controlled.

## 22.6 Narrative
- [ ] Dialogue branches + story-flag consequences.
- [ ] Mission progression/completion/failure states correct.
- [ ] Player choice alters downstream availability.
- [ ] Save/load preserves story + mission + relationships.

## 22.7 Build
- [ ] Development build runs in-editor.
- [ ] Test build runs outside editor.
- [ ] Shipping Windows build launches & restarts cleanly.
- [ ] Required assets present; no broken references; input/audio/save verified.

## Performance (§19.5)
Use **Unreal Insights**; record Game/Render/RHI/GPU/Physics/Animation threads,
draw calls, NPC count, memory, streaming. Measure before/after each optimization.
Report **measured** FPS, never estimate.
