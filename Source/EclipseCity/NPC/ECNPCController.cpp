// Copyright Eclipse City Project. All Rights Reserved.

#include "NPC/ECNPCController.h"

#include "NPC/ECNPCCharacter.h"
#include "EclipseCity.h"

#include "StateTree.h"
#include "StateTreeComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISense_Sight.h"

AECNPCController::AECNPCController()
{
	// Perception: sight + hearing only (no omniscient AI, §9.8).
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception"));
	SetPerceptionComponent(*PerceptionComponent);

	if (UAISenseConfig_Sight* Sight = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig")))
	{
		Sight->SightRadius = 1200.f;
		Sight->LoseSightRadius = 1500.f;
		Sight->PeripheralVisionAngleDegrees = 75.f;
		Sight->SetMaxAge(5.f);
		PerceptionComponent->SensesConfig.Add(Sight);
	}
	if (UAISenseConfig_Hearing* Hearing = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig")))
	{
		Hearing->HearingRange = 1500.f;
		Hearing->SetMaxAge(5.f);
		PerceptionComponent->SensesConfig.Add(Hearing);
	}
	PerceptionComponent->SetDominantSense(UAISense_Sight::StaticClass());
}

void AECNPCController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ControlledNPC = Cast<AECNPCCharacter>(InPawn);

	// Start the StateTree logic if present on the pawn.
	if (ControlledNPC && !StateTreeAsset.IsNull())
	{
		if (UStateTreeComponent* ST = ControlledNPC->FindComponentByClass<UStateTreeComponent>())
		{
			if (UStateTree* Tree = StateTreeAsset.LoadSynchronous())
			{
				ST->SetStateTree(Tree);
				ST->StartLogic();
				bStateTreeStarted = true;
			}
		}
	}

	if (PerceptionComponent)
	{
		PerceptionComponent->OnPerceptionUpdated.AddDynamic(this, &AECNPCController::OnPerceptionUpdated);
	}
}

void AECNPCController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// Heavy schedule evaluation runs in the StateTree / world sim, not here.
}

void AECNPCController::OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors)
{
	for (AActor* Actor : UpdatedActors)
	{
		if (!Actor)
		{
			continue;
		}
		// React to perceived actors: route to StateTree event / memory as needed.
		UE_LOG(LogECNPC, VeryVerbose, TEXT("NPC %s perceived %s"),
			ControlledNPC ? *ControlledNPC->GetName() : TEXT("?"), *Actor->GetName());
	}
}
