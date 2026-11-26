// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameplayTagContainer.h"
#include "ECWorldSimulationSubsystem.generated.h"

/**
 * Orchestrates the living city (§0.1 Pillar E, §3.2, §9). Coordinates the other
 * world subsystems and tracks the active district under the player so traffic
 * density, audio soundscapes and NPC routines can vary by location (§3.1, §15.1).
 *
 * Spawning of individual NPCs/traffic is delegated to the dedicated subsystems
 * (NPC manager / traffic) so this stays a thin coordinator.
 */
UCLASS()
class ECLIPSECITY_API UECWorldSimulationSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	/** Called once from GameMode::StartPlay after other subsystems are ready. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|World")
	void BeginWorldSimulation();

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|World")
	FGameplayTag GetActiveDistrict() const { return ActiveDistrict; }

	/** Determine district from player world position (uses EC.District.* tags). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|World")
	void UpdateActiveDistrict();

protected:
	UPROPERTY()
	FGameplayTag ActiveDistrict;

	bool bInitialized = false;

	// District boundary centers (world-space) — authored/extended in-editor (§3.1).
	UPROPERTY(EditDefaultsOnly, Category = "Eclipse City|Districts")
	TMap<FGameplayTag, FVector> DistrictCenters;
};
