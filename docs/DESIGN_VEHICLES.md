# Eclipse City — Vehicle Design (§7)

## Strategy
- **Physics:** Chaos via `UWheeledVehicleMovementComponent4W` — never transform
  teleportation (§23-7).
- **Data-driven:** every archetype is a `UECVehicleConfig` data asset applied at
  `BeginPlay` through `UECVehicleConfig::ApplyTo()`. Designers tune feel without
  touching C++.
- **Two AI tiers (§10.2):** near vehicles are full Chaos actors with
  `AECVehicleController`; far traffic is simplified (Mass/path-based, future).

## Required archetypes (§7.1)
| Class tag | Asset | Distinct feel |
|---|---|---|
| `EC.Vehicle.Class.Sedan` | `DA_Vehicle_Sedan` | Balanced, neutral handling. |
| `EC.Vehicle.Class.SportSedan` | `DA_Vehicle_SportSedan` | Higher torque, stiffer, quicker steer. |
| `EC.Vehicle.Class.Hatchback` | `DA_Vehicle_Hatchback` | Light, flickable, less stable at speed. |
| `EC.Vehicle.Class.SUV` | `DA_Vehicle_SUV` | Heavy, high CoM, planted, slow steer. |
| `EC.Vehicle.Class.Van` | `DA_Vehicle_Van` | Utility, cargo mass, soft suspension. |

## Tuning fields (all on the data asset)
Mass, inertia scale, engine torque curve (normalized RPM → torque), idle/max RPM,
automatic vs manual gear ratios + final drive, steering curve (speed → angle) +
steer speed, drag + downforce, and **per-wheel** setups (BoneName **must match the
mesh**, wheel class carrying suspension stiffness/damping/travel + tire friction).

## Surfaces & grip (§7.6)
Wetness from `UECWeatherSubsystem` scales a grip multiplier (1.0 dry → 0.7 storm).
Per-surface Physical Materials (asphalt/concrete/gravel/dirt/grass) further modulate
tire friction via the wheel class. Validate on each surface; avoid instant rotation.

## Damage (§7.8)
Cosmetic `DamageState` [0,1] accrues from `OnComponentHit` impulse above a threshold
and is replicated. **Real** deformation uses Geometry Collections (§8.3, BLOCKED) —
configured per-panel in-editor, with debris limits and cleanup.

## Audio (§7.10, §15.2)
Per-vehicle MetaSound engine profile (idle/load/speed/gear/brake/tire/collision)
with interior vs exterior attenuation. `GetSpeedKmh` / `GetEngineRPM` / `GetCurrentGear`
feed the MetaSound parameters.

## Editor assets still required (BLOCKED)
Skeletal meshes + physics assets with correct wheel bone pivots, wheel Blueprint
classes (suspension/friction), engine MetaSound graphs, and the config data assets
themselves. The C++ `EC_VehicleConfig` defines their schema.
