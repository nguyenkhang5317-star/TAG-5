// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "ECInteractionInterface.generated.h"

class APawn;

/**
 * Native interaction interface implemented by any world object the player (or an
 * NPC) can interact with: NPCs (converse), vehicles (enter), doors, clues,
 * shop counters, smart-object seats, etc. (§14)
 *
 * Using an interface keeps the player character free of per-type hardcoded logic
 * (§14: "Use interaction interfaces rather than hardcoding every object type").
 */
UINTERFACE(MinimalAPI, Blueprintable)
class UECInteractable : public UInterface
{
	GENERATED_BODY()
};

class ECLIPSECITY_API IECInteractable
{
	GENERATED_BODY()

public:
	/** Text shown in the interaction prompt (e.g. "Talk to Mira", "Enter Vehicle"). */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interaction")
	FText GetInteractionPrompt(APawn* Interactor) const;

	/** Whether the interaction is currently valid (distance/visibility/state). */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interaction")
	bool CanInteract(APawn* Interactor) const;

	/** Perform the interaction. */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interaction")
	void OnInteract(APawn* Interactor);

	/** The GameplayTag verb for this interaction (EC.Interact.*). */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interaction")
	FGameplayTag GetInteractionVerb() const;
};
