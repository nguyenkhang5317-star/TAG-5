// Copyright Eclipse City Project. All Rights Reserved.

#include "World/ECWorldSimulationSubsystem.h"

#include "Core/ECPlayerCharacter.h"
#include "Utilities/ECTags.h"
#include "EclipseCity.h"

TStatId UECWorldSimulationSubsystem::GetStatId() const
{
	return TStatId::CreateStatIdString(TEXT("UECWorldSimulationSubsystem"));
}

#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void UECWorldSimulationSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	bInitialized = false;
}

void UECWorldSimulationSubsystem::Tick(float DeltaTime)
{
	if (!bInitialized)
	{
		return;
	}
	// Lightweight: only re-evaluate the active district periodically.
	static float Accum = 0.f;
	Accum += DeltaTime;
	if (Accum >= 1.0f)
	{
		Accum = 0.f;
		UpdateActiveDistrict();
	}
}

void UECWorldSimulationSubsystem::BeginWorldSimulation()
{
	bInitialized = true;
	UpdateActiveDistrict();
	UE_LOG(LogECWorld, Log, TEXT("World simulation began."));
}

void UECWorldSimulationSubsystem::UpdateActiveDistrict()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	APlayerController* PC = World->GetFirstPlayerController();
	AECPlayerCharacter* Pawn = PC ? Cast<AECPlayerCharacter>(PC->GetPawn()) : nullptr;
	if (!Pawn)
	{
		return;
	}

	const FVector Pos = Pawn->GetActorLocation();
	FGameplayTag Best = ActiveDistrict;
	float BestDistSq = MAX_flt;

	for (const TPair<FGameplayTag, FVector>& Pair : DistrictCenters)
	{
		const float D = FVector::DistSquared(Pos, Pair.Value);
		if (D < BestDistSq)
		{
			BestDistSq = D;
			Best = Pair.Key;
		}
	}

	if (Best != ActiveDistrict)
	{
		ActiveDistrict = Best;
		UE_LOG(LogECWorld, Verbose, TEXT("Active district -> %s"), *Best.ToString());
	}
}
