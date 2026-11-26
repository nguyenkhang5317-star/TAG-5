// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ECDialogueTypes.generated.h"

/** A player-selectable dialogue response (§12.6, §12.13). */
USTRUCT(BlueprintType)
struct FECDialogueChoice
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText ChoiceText;

	/** Story flag set when this choice is picked (drives consequences). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FGameplayTag ResultFlag;

	/** Next node to present; NAME_None ends the conversation. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName NextNodeID = NAME_None;
};

/** One beat of a conversation. */
USTRUCT(BlueprintType)
struct FECDialogueNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName SpeakerID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText Line;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TArray<FECDialogueChoice> Choices;

	/** Node shown if the player just continues (no choices). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName ContinueNodeID = NAME_None;
};

/**
 * Authored conversation tree (Data Asset). NPC profiles reference one by DialogueID.
 * Dialogue reflects identity/mood/relationship via the speaker's profile (§9.13).
 */
UCLASS(BlueprintType)
class ECLIPSECITY_API UECDialogueTree : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dialogue")
	FName RootNodeID = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dialogue")
	TMap<FName, FECDialogueNode> Nodes;

#if WITH_EDITORONLY_DATA
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("ECDialogueTree", GetFName());
	}
#endif
};
