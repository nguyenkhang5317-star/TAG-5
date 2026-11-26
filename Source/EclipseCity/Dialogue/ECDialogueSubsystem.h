// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ECDialogueTypes.h"
#include "ECDialogueSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnDialogueLine, FName, SpeakerID, const FText&, Line, const TArray<FECDialogueChoice>&, Choices);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDialogueEnded);

class AECNPCCharacter;

/**
 * Drives contextual conversations (§12.6, §12.13). Resolves a dialogue tree by ID,
 * presents nodes to the UI, and commits player choices as story flags so they have
 * real narrative consequences. The actual voice/face performance is authored in the
 * editor via MetaHuman facial animation on important characters (§6.6).
 */
UCLASS()
class ECLIPSECITY_API UECDialogueSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Register an authored tree so it can be looked up by DialogueID. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Dialogue")
	void RegisterDialogueTree(UECDialogueTree* Tree);

	/** Begins a conversation with an NPC (uses the NPC's profile DialogueID). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Dialogue")
	bool StartConversation(AECNPCCharacter* NPC, APlayerController* Player);

	/** Called by the UI when the player selects a choice index. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Dialogue")
	void SelectChoice(int32 ChoiceIndex);

	UPROPERTY(BlueprintAssignable, Category = "Eclipse City|Dialogue")
	FOnDialogueLine OnDialogueLine;

	UPROPERTY(BlueprintAssignable, Category = "Eclipse City|Dialogue")
	FOnDialogueEnded OnDialogueEnded;

	UFUNCTION(BlueprintPure, Category = "Eclipse City|Dialogue")
	bool IsInConversation() const { return bActive; }

protected:
	void PresentNode(const FName& NodeID);

	UPROPERTY()
	TMap<FName, TObjectPtr<UECDialogueTree>> Trees;

	UPROPERTY()
	TObjectPtr<UECDialogueTree> ActiveTree = nullptr;

	FName CurrentNodeID = NAME_None;
	bool bActive = false;
};
