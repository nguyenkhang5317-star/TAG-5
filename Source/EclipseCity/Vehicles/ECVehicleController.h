// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ECVehicleController.generated.h"

class AECVehicleBase;

/**
 * AI controller for NPC / traffic vehicles (§10.2 far-simulation also uses this
 * for near vehicles). Drives the Chaos vehicle toward a sequence of waypoints
 * using throttle/steer toward the next target; braking on approach.
 *
 * It is intentionally lightweight — full behavioral AI (schedules, perception)
 * belongs to pedestrian NPCs. Traffic uses simpler steering (§10.3).
 */
UCLASS()
class ECLIPSECITY_API AECVehicleController : public AAIController
{
	GENERATED_BODY()

public:
	AECVehicleController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaSeconds) override;

	/** Sets the route the vehicle should follow (world-space points). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Traffic")
	void SetRoute(const TArray<FVector>& InRoute);

	/** Desired cruise speed (cm/s). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Eclipse City|Traffic")
	float CruiseSpeed = 900.f;

protected:
	UPROPERTY()
	TObjectPtr<AECVehicleBase> ControlledVehicle = nullptr;

	TArray<FVector> Route;
	int32 RouteIndex = 0;

	void DriveToward(const FVector& Target);
};
