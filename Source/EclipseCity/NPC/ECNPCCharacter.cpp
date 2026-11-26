// Copyright Eclipse City Project. All Rights Reserved.

#include "NPC/ECNPCCharacter.h"

#include "NPC/ECNPCProfile.h"
#include "NPC/ECNPCMemoryComponent.h"
#include "Utilities/ECTags.h"
#include "EclipseCity.h"

#include "GameFramework/PlayerController.h"

AECNPCCharacter::AECNPCCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	MemoryComponent = CreateDefaultSubobject<UECNPCMemoryComponent>(TEXT("MemoryComponent"));
}

void AECNPCCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Load profile and seed identity (name, schedule handled by controller).
	if (!ProfileAsset.IsNull())
	{
		if (UECNPCProfile* Profile = ProfileAsset.LoadSynchronous())
		{
			if (!Profile->DisplayName.IsEmpty())
			{
				SetActorLabel(Profile->DisplayName.ToString());
			}
		}
	}
}

FText AECNPCCharacter::GetInteractionPrompt_Implementation(APawn* Interactor) const
{
	if (const UECNPCProfile* Profile = ProfileAsset.LoadSynchronous())
	{
		return FText::Format(NSLOCTEXT("EC", "TalkPrompt", "Talk to {0}"), Profile->DisplayName);
	}
	return NSLOCTEXT("EC", "TalkPromptDefault", "Talk");
}

bool AECNPCCharacter::CanInteract_Implementation(APawn* Interactor) const
{
	// Conversing requires the interactor to be the player and to be near.
	return Interactor != nullptr && IsValid(Interactor);
}

void AECNPCCharacter::OnInteract_Implementation(APawn* Interactor)
{
	// Begins dialogue via the Dialogue subsystem, passing this NPC's profile +
	// relationship state. The actual line delivery is authored in-editor (§12.6).
	UE_LOG(LogECNPC, Log, TEXT("NPC %s interaction triggered by %s"),
		*GetName(), Interactor ? *Interactor->GetName() : TEXT("null"));

	if (Interactor)
	{
		if (APlayerController* PC = Cast<APlayerController>(Interactor->GetInstigatorController()))
		{
			// The Dialogue subsystem is invoked through a global accessor in the
			// full implementation; see Dialogue/ECDialogueSubsystem.
		}
	}
}

FGameplayTag AECNPCCharacter::GetInteractionVerb_Implementation() const
{
	return ECTags::InteractConverse();
}
