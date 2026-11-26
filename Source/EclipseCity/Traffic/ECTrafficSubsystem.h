// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameplayTagContainer.h"
#include "ECTrafficTypes.h"
#include "ECTrafficSubsystem.generated.h"

class AECVehicleBase;
class AECVehicleController;

/**
 * Traffic + pedestrian-flow director (§10). Owns the road graph, decides spawn
 * density by time / district / weather (§10.4), and spawns near vehicles as real
 * Chaos actors with AI controllers (§10.2 near tier). Far/simplified crowd is
 * handled by Mass (see Crowd/) — this subsystem focuses on vehicle traffic.
 *
 * Design keeps a bounded active pool and despawns vehicles that leave the playable
 * region (§19.4, §10.5).
 */
UCLASS()
class ECLIPSECITY_API UECTrafficSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(UECTrafficSubsystem, STATGROUP_Tickables); }

	/** Called from GameMode::StartPlay. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Traffic")
	void InitializeTraffic();

	/** Register a road-graph node (authored in-editor / PCG, §10.1). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Traffic")
	void RegisterTrafficNode(const FECTrafficNode& Node);

	/** Classes used when spawning traffic (set in editor / Blueprint). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|Traffic")
	TSubclassOf<AECVehicleBase> TrafficVehicleClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|Traffic")
	TSubclassOf<AECVehicleController> TrafficControllerClass;

	/** Max simultaneously simulated near vehicles (perf cap, §19.2). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Eclipse City|Traffic")
	int32 MaxActiveVehicles = 24;

protected:
	float ComputeDensityMultiplier() const;

	void SpawnTick(float DeltaTime);

	UPROPERTY()
	TArray<FECTrafficNode> RoadGraph;

	UPROPERTY()
	TArray<TObjectPtr<AECVehicleBase>> ActiveVehicles;

	float SpawnAccumulator = 0.f;
};
