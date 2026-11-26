// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ECScheduleTypes.generated.h"

/** Social role of an NPC (drives schedule + behavior variety). */
UENUM(BlueprintType)
enum class EECRole : uint8
{
	Civilian	UMETA(DisplayName = "Civilian"),
	Vendor		UMETA(DisplayName = "Vendor"),
	Worker		UMETA(DisplayName = "Worker"),
	Official	UMETA(DisplayName = "City Official"),
	Contact		UMETA(DisplayName = "Story Contact")
};

/** High-level NPC activity state used by StateTree / BehaviorTree (§9.6). */
UENUM(BlueprintType)
enum class EECNPCActivity : uint8
{
	AtHome			UMETA(DisplayName = "At Home"),
	Commuting		UMETA(DisplayName = "Commuting"),
	Working			UMETA(DisplayName = "Working"),
	Shopping		UMETA(DisplayName = "Shopping"),
	Eating			UMETA(DisplayName = "Eating"),
	Socializing		UMETA(DisplayName = "Socializing"),
	ReturningHome	UMETA(DisplayName = "Returning Home"),
	ReactingToEvent UMETA(DisplayName = "Reacting to Event"),
	RecoveringRoutine UMETA(DisplayName = "Recovering Routine")
};

/** Emotion state affecting dialogue/animation (§9.10). */
UENUM(BlueprintType)
enum class EECNPCStarredEmotion : uint8
{
	Calm		UMETA(DisplayName = "Calm"),
	Happy		UMETA(DisplayName = "Happy"),
	Curious		UMETA(DisplayName = "Curious"),
	Confused	UMETA(DisplayName = "Confused"),
	Worried		UMETA(DisplayName = "Worried"),
	Frustrated	UMETA(DisplayName = "Frustrated"),
	Sad			UMETA(DisplayName = "Sad"),
	Surprised	UMETA(DisplayName = "Surprised"),
	Excited		UMETA(DisplayName = "Excited")
};

/** One timed entry in an NPC's daily schedule (§9.5). */
USTRUCT(BlueprintType)
struct FECScheduleEntry
{
	GENERATED_BODY()

	/** Start hour [0,24). Entries are evaluated in order; first StartHour <= current. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Schedule")
	float StartHour = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Schedule")
	EECNPCActivity Activity = EECNPCActivity::Working;

	/** Named location the NPC travels to for this activity (resolved by world sim). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Schedule")
	FName LocationTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Schedule")
	FGameplayTag DistrictTag;
};

/** Returns the activity active at the given hour for a schedule. */
static EECNPCActivity GetActivityForHour(const TArray<FECScheduleEntry>& Schedule, float Hour)
{
	EECNPCActivity Result = EECNPCActivity::AtHome;
	float Best = -1.f;
	for (const FECScheduleEntry& E : Schedule)
	{
		if (Hour >= E.StartHour && E.StartHour > Best)
		{
			Best = E.StartHour;
			Result = E.Activity;
		}
	}
	return Result;
}
