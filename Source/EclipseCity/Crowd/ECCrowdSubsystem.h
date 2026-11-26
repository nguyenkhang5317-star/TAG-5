// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "ECCrowdSubsystem.generated.h"

/**
 * Coordinates the ambient pedestrian crowd via Mass Entity (§9.2, §9.3).
 *
 * Real crowd simulation requires Mass assets configured in-editor:
 *   - A Mass Entity Config asset (entity template with the crowd fragments).
 *   - A Mass Spawner (UMassSpawnerSubsystem) with spawn points / PCG distribution.
 *   - Mass Processors for movement, LOD, and activity selection.
 *
 * This C++ subsystem owns the density/LOD policy and references the authored
 * Mass config; the actual entity processing runs in Mass (editor/BP-wired).
 * Status: PROTOTYPE — Mass assets are BLOCKED in this headless environment.
 */
UCLASS()
class ECLIPSECITY_API UECCrowdSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Begin crowd simulation (called from GameMode once the district is ready). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Crowd")
	void InitializeCrowd();

	/** Maximum ambient pedestrians allowed near the player (perf cap, §19.2). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Eclipse City|Crowd")
	int32 MaxCrowdMembers = 400;

	/** Spawn density multiplier by district/time is applied by the Mass spawner. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Eclipse City|Crowd")
	float DensityMultiplier = 1.f;

protected:
	bool bInitialized = false;
};
