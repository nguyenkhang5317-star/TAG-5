// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ECScheduleTypes.h"
#include "ECInteractionInterface.h"
#include "ECNPCCharacter.generated.h"

class UECNPCMemoryComponent;
class UECNPCProfile;

/**
 * Important NPC character (Group A, §9.1). Has a profile, memory, emotion, and a
 * daily routine driven by a StateTree on its controller. Implements IECInteractable
 * so the player can converse with it (§14).
 */
UCLASS(Blueprintable)
class ECLIPSECITY_API AECNPCCharacter : public ACharacter, public IECInteractable
{
	GENERATED_BODY()

public:
	AECNPCCharacter(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Eclipse City|NPC")
	TObjectPtr<UECNPCMemoryComponent> MemoryComponent;

	/** Profile data asset (authored in editor). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|NPC")
	TSoftObjectPtr<UECNPCProfile> ProfileAsset;

	/** Current routine activity; updated by the controller each evaluation. */
	UPROPERTY(BlueprintReadOnly, Category = "Eclipse City|NPC")
	EECNPCActivity CurrentActivity = EECNPCActivity::AtHome;

	// ---- IECInteractable ----
	virtual FText GetInteractionPrompt_Implementation(APawn* Interactor) const override;
	virtual bool CanInteract_Implementation(APawn* Interactor) const override;
	virtual void OnInteract_Implementation(APawn* Interactor) override;
	virtual FGameplayTag GetInteractionVerb_Implementation() const override;

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|NPC")
	void SetCurrentActivity(EECNPCActivity Activity) { CurrentActivity = Activity; }
};
