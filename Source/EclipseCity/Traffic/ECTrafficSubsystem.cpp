// Copyright Eclipse City Project. All Rights Reserved.

#include "Traffic/ECTrafficSubsystem.h"

#include "Vehicles/ECVehicleBase.h"
#include "Vehicles/ECVehicleController.h"
#include "World/ECWorldTimeSubsystem.h"
#include "World/ECWeatherSubsystem.h"
#include "World/ECWorldSimulationSubsystem.h"
#include "EclipseCity.h"

#include "Engine/World.h"

void UECTrafficSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// Depends on time/weather/district to modulate density (§10.4).
	Collection.InitializeDependency(UECWorldTimeSubsystem::StaticClass());
	Collection.InitializeDependency(UECWeatherSubsystem::StaticClass());
	Collection.InitializeDependency(UECWorldSimulationSubsystem::StaticClass());
}

void UECTrafficSubsystem::Tick(float DeltaTime)
{
	SpawnTick(DeltaTime);
}

void UECTrafficSubsystem::InitializeTraffic()
{
	UE_LOG(LogECTraffic, Log, TEXT("Traffic subsystem initialized with %d road nodes."), RoadGraph.Num());
}

void UECTrafficSubsystem::RegisterTrafficNode(const FECTrafficNode& Node)
{
	RoadGraph.Add(Node);
}

float UECTrafficSubsystem::ComputeDensityMultiplier() const
{
	float Mult = 1.f;

	// Time of day: rush hours busier (§10.4, §11.3).
	if (const UECWorldTimeSubsystem* T = GetWorld()->GetSubsystem<UECWorldTimeSubsystem>())
	{
		const float H = T->GetTimeOfDay();
		if ((H >= 7.f && H <= 9.f) || (H >= 17.f && H <= 19.f))
		{
			Mult *= 1.6f;
		}
		else if (H >= 23.f || H < 5.f)
		{
			Mult *= 0.3f;
		}
	}

	// Weather: heavy rain / storm reduces traffic (§11.2).
	if (const UECWeatherSubsystem* W = GetWorld()->GetSubsystem<UECWeatherSubsystem>())
	{
		if (W->GetWetness() > 0.8f)
		{
			Mult *= 0.6f;
		}
	}
	return Mult;
}

void UECTrafficSubsystem::SpawnTick(float DeltaTime)
{
	if (!TrafficVehicleClass || RoadGraph.Num() == 0)
	{
		return;
	}

	SpawnAccumulator += DeltaTime;

	// Despawn vehicles that have drifted too far from the player region.
	const float MaxDistSq = 60000.f * 60000.f;
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		const FVector PlayerLoc = PC->GetPawn() ? PC->GetPawn()->GetActorLocation() : FVector::ZeroVector;
		for (int32 i = ActiveVehicles.Num() - 1; i >= 0; --i)
		{
			AECVehicleBase* V = ActiveVehicles[i];
			if (!IsValid(V) || FVector::DistSquared(PlayerLoc, V->GetActorLocation()) > MaxDistSq)
			{
				if (IsValid(V)) V->Destroy();
				ActiveVehicles.RemoveAt(i);
			}
		}
	}

	// Throttle spawning; respect the active pool cap.
	const float Interval = 2.0f / FMath::Max(0.1f, ComputeDensityMultiplier());
	if (SpawnAccumulator < Interval)
	{
		return;
	}
	SpawnAccumulator = 0.f;

	if (ActiveVehicles.Num() >= MaxActiveVehicles)
	{
		return;
	}

	const FECTrafficNode& Node = RoadGraph[FMath::RandHelper(RoadGraph.Num())];
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AECVehicleBase* Vehicle = GetWorld()->SpawnActor<AECVehicleBase>(TrafficVehicleClass, Node.Location, FRotator::ZeroRotator, Params);
	if (Vehicle)
	{
		if (TrafficControllerClass)
		{
			if (AECVehicleController* VC = GetWorld()->SpawnActor<AECVehicleController>(TrafficControllerClass))
			{
				VC->Possess(Vehicle);
				// Give the vehicle a simple loop route from this node's connections.
				TArray<FVector> Route;
				Route.Add(Node.Location);
				for (int32 C : Node.Connections)
				{
					if (RoadGraph.IsValidIndex(C))
					{
						Route.Add(RoadGraph[C].Location);
					}
				}
				VC->SetRoute(Route);
			}
		}
		ActiveVehicles.Add(Vehicle);
	}
}
