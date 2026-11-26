// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MassEntityTypes.h"
#include "ECMassCrowdTypes.generated.h"

/**
 * Mass Entity fragments for ambient crowd NPCs (Group B, §9.2).
 *
 * These are data-only fragments (no heavy decision logic) so thousands of
 * pedestrians can be simulated data-oriented. Heavy logic (schedules, perception,
 * dialogue) is reserved for important NPCs (Group A) — never for the crowd.
 */
USTRUCT()
struct FECCrowdSimulationFragment : public FMassFragment
{
	GENERATED_BODY()

	/** Index into the appearance archetype table (mesh/material variant). */
	UPROPERTY()
	int32 AppearanceIndex = 0;

	/** Index into the activity table (walk / stand / wait / shop). */
	UPROPERTY()
	int32 ActivityIndex = 0;

	/** Desired movement speed (cm/s) for this pedestrian. */
	UPROPERTY()
	float DesiredSpeed = 120.f;

	/** Simulation LOD: 0 near (full), 1 medium, 2 far (lightweight). */
	UPROPERTY()
	uint8 SimLOD = 0;
};

USTRUCT()
struct FECCrowdAppearanceFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY()
	int32 MeshIndex = 0;

	UPROPERTY()
	int32 MaterialIndex = 0;
};

/** Tracks a crowd member's current destination so processors can path to it. */
USTRUCT()
struct FECCrowdDestinationFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY()
	FVector Destination = FVector::ZeroVector;

	UPROPERTY()
	float ArrivalRadius = 150.f;
};
