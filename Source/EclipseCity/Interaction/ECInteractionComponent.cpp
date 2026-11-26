// Copyright Eclipse City Project. All Rights Reserved.

#include "Interaction/ECInteractionComponent.h"

#include "Interaction/ECInteractionInterface.h"
#include "EclipseCity.h"

#include "Engine/World.h"
#include "GameFramework/Pawn.h"

UECInteractionComponent::UECInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	SetIsReplicatedByDefault(false);
}

void UECInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	ScanAccumulator += DeltaTime;
	if (ScanAccumulator >= ScanInterval)
	{
		ScanAccumulator = 0.f;
		ScanForTarget();
	}
}

void UECInteractionComponent::ScanForTarget()
{
	AActor* Owner = GetOwner();
	if (!Owner || !Owner->GetWorld())
	{
		return;
	}

	// Find the nearest actor implementing IECInteractable within range that
	// reports CanInteract == true. Uses a sphere overlap for cheap broadphase.
	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(ECInteraction), false, Owner);
	const bool bFound = Owner->GetWorld()->OverlapMultiByChannel(
		Overlaps,
		Owner->GetActorLocation(),
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(InteractionRange),
		Params);

	AActor* Best = nullptr;
	float BestDistSq = InteractionRange * InteractionRange;

	if (bFound)
	{
		for (const FOverlapResult& O : Overlaps)
		{
			AActor* Candidate = O.GetActor();
			if (!Candidate || !Candidate->Implements<UECInteractable>())
			{
				continue;
			}
			const float DistSq = FVector::DistSquared(Owner->GetActorLocation(), Candidate->GetActorLocation());
			const bool bCan = IECInteractable::Execute_CanInteract(Candidate, Cast<APawn>(Owner));
			if (bCan && DistSq < BestDistSq)
			{
				BestDistSq = DistSq;
				Best = Candidate;
			}
		}
	}

	if (Best != CurrentTarget)
	{
		CurrentTarget = Best;
		CurrentPrompt = Best ? IECInteractable::Execute_GetInteractionPrompt(Best, Cast<APawn>(Owner)) : FText::GetEmpty();
		OnInteractionTargetChanged.Broadcast(CurrentTarget);
	}
}

void UECInteractionComponent::ExecuteInteraction()
{
	if (!CurrentTarget)
	{
		return;
	}
	IECInteractable::Execute_OnInteract(CurrentTarget, Cast<APawn>(GetOwner()));
	OnInteractionExecuted.Broadcast(CurrentTarget);

	// Re-scan immediately so prompt state updates after the action.
	ScanForTarget();
}
