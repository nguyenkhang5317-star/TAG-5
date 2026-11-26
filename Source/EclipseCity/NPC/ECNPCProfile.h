// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ECScheduleTypes.h"
#include "ECNPCProfile.generated.h"

/**
 * Identity + routine definition for an important NPC (Group A, §9.1, §9.4).
 *
 * Background pedestrians (Group B / Mass crowd) do NOT use this full profile —
 * they use lightweight Mass fragments (§9.2). Only named characters get a profile.
 */
UCLASS(BlueprintType)
class ECLIPSECITY_API UECNPCProfile : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Stable unique identity (used for save/load + memory + relationships). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Identity")
	FName UniqueID;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Identity")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Identity")
	EECRole Role = EECRole::Civilian;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Identity")
	FText PersonalityBlurb;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Identity")
	bool bIsImportant = false;

	/** Where the NPC lives / works (resolved to a world location by world sim). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Routine")
	FName HomeLocationTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Routine")
	FName WorkLocationTag;

	/** Daily schedule (§9.5). Ordered by StartHour. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Routine")
	TArray<FECScheduleEntry> Schedule;

	/** Dialogue tree asset ID used by the Dialogue subsystem (§12.6, §15.3). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Story")
	FName DialogueID;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Story")
	FText PersonalConflict;

#if WITH_EDITORONLY_DATA
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("ECNPCProfile", GetFName());
	}
#endif
};
