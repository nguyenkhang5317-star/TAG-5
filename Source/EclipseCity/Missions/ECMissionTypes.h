// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ECMissionTypes.generated.h"

/** Canonical mission lifecycle state (also mirrored by EC.Mission.State.* tags). */
UENUM(BlueprintType)
enum class EECMissionState : uint8
{
	Locked			UMETA(DisplayName = "Locked"),
	Available		UMETA(DisplayName = "Available"),
	Active			UMETA(DisplayName = "Active"),
	ObjectiveComplete UMETA(DisplayName = "Objective Completed"),
	Completed		UMETA(DisplayName = "Completed"),
	Failed			UMETA(DisplayName = "Failed")
};

/** A single objective within a mission (§13.2). */
USTRUCT(BlueprintType)
struct FECMissionObjective
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mission")
	FName ObjectiveID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mission")
	FText Description;

	/** Optional story flag that, when set, auto-completes this objective. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mission")
	FGameplayTag CompletionFlag;
};

/** Runtime instance state for an activated mission. */
USTRUCT(BlueprintType)
struct FECMissionInstance
{
	GENERATED_BODY()

	UPROPERTY()
	FName MissionID;

	UPROPERTY()
	EECMissionState State = EECMissionState::Locked;

	UPROPERTY()
	TArray<bool> ObjectiveCompletion;
};
