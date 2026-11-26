// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ECMissionTypes.h"
#include "ECMissionData.generated.h"

/**
 * Data-driven mission definition (§13, §13.2). Authored as a Data Asset; the
 * mission logic is configuration, not hardcoded in code. State machine is owned
 * by UEC_MissionManagerSubsystem.
 */
UCLASS(BlueprintType)
class ECLIPSECITY_API UEC_MissionData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	FName MissionID;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	FText Title;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	FGameplayTag TypeTag; // EC.Mission.Type.*

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	TArray<FECMissionObjective> Objectives;

	/** Flag that must be present before this mission becomes Available. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission|Flow")
	FGameplayTag PrerequisiteFlag;

	/** Flag set when the mission is first offered/started. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission|Flow")
	FGameplayTag StartFlag;

	/** Flags set when the mission completes (drives story/narrative). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission|Flow")
	TArray<FGameplayTag> OnCompleteSetFlags;

	/** NPCs involved (profile IDs), for scheduling/dialogue wiring. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission|Cast")
	TArray<FName> InvolvedNPCIDs;

#if WITH_EDITORONLY_DATA
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("ECMissionData", GetFName());
	}
#endif
};
