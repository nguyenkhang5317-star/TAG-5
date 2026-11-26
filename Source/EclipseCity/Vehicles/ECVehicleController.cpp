// Copyright Eclipse City Project. All Rights Reserved.

#include "Vehicles/ECVehicleController.h"

#include "Vehicles/ECVehicleBase.h"
#include "EclipseCity.h"

#include "WheeledVehicleMovementComponent4W.h"

AECVehicleController::AECVehicleController()
{
	bSetControlRotationFromPawnOrientation = false;
}

void AECVehicleController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ControlledVehicle = Cast<AECVehicleBase>(InPawn);
	RouteIndex = 0;
}

void AECVehicleController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!ControlledVehicle || Route.Num() == 0)
	{
		return;
	}

	const FVector Target = Route[RouteIndex];
	const float Dist = FVector::Dist(ControlledVehicle->GetActorLocation(), Target);
	if (Dist < 300.f)
	{
		RouteIndex = (RouteIndex + 1) % Route.Num();
		return;
	}
	DriveToward(Target);
}

void AECVehicleController::SetRoute(const TArray<FVector>& InRoute)
{
	Route = InRoute;
	RouteIndex = 0;
}

void AECVehicleController::DriveToward(const FVector& Target)
{
	if (!ControlledVehicle || !ControlledVehicle->VehicleMovement)
	{
		return;
	}
	UWheeledVehicleMovementComponent4W* Mov = ControlledVehicle->VehicleMovement;

	const FVector ToTarget = Target - ControlledVehicle->GetActorLocation();
	const FVector Forward = ControlledVehicle->GetActorForwardVector();
	const float ForwardDot = FVector::DotProduct(Forward.GetSafeNormal(), ToTarget.GetSafeNormal());

	// Steering: signed angle between forward and target direction.
	const FVector Right = ControlledVehicle->GetActorRightVector();
	const float SideDot = FVector::DotProduct(Right.GetSafeNormal(), ToTarget.GetSafeNormal());
	const float Steer = FMath::Clamp(SideDot * 2.f, -1.f, 1.f);
	Mov->SetSteerInput(Steer);

	// Throttle / brake based on alignment and distance.
	const float Throttle = (ForwardDot > 0.3f) ? 1.f : 0.4f;
	Mov->SetThrottleInput(Throttle);
	Mov->SetBrakeInput(ForwardDot < -0.3f ? 1.f : 0.f);
	Mov->SetHandbrakeInput(false);
}
