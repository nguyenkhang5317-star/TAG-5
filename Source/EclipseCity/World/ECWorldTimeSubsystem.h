// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameplayTagContainer.h"
#include "ECWorldTimeSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTimeOfDayChanged, float, NewTimeOfDay, int32, DayCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDayPhaseChanged, FGameplayTag, NewPhaseTag);

/**
 * Centralized world clock (§11.3). The single source of truth for time of day,
 * consumed by lighting (sun angle), schedules, traffic density, and business hours.
 *
 * Advances continuously; scale via DayLengthMinutes so a full day can be a few
 * minutes or many. Broadcasts changes for other systems to react to.
 */
UCLASS()
class ECLIPSECITY_API UECWorldTimeSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Time")
	void SetTimeOfDay(float Hours) { TimeOfDay = FMath::Fmod(Hours, 24.f); BroadcastTime(); }

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Time")
	float GetTimeOfDay() const { return TimeOfDay; }

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Time")
	int32 GetDayCount() const { return DayCount; }

	/** Current day phase as a GameplayTag (EC.Time.*). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Time")
	FGameplayTag GetCurrentPhaseTag() const;

	/** Real-minute length of one in-game day. Lower = faster day cycle. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Eclipse City|Time", meta = (ClampMin = "1"))
	float DayLengthMinutes = 48.f;

	UPROPERTY(BlueprintAssignable, Category = "Eclipse City|Time")
	FOnTimeOfDayChanged OnTimeOfDayChanged;

	UPROPERTY(BlueprintAssignable, Category = "Eclipse City|Time")
	FOnDayPhaseChanged OnDayPhaseChanged;

protected:
	void BroadcastTime();
	void UpdatePhase();

	/** Maps a phase index (0 Morning .. 5 LateNight) to its GameplayTag. */
	FGameplayTag MakeTimeTag(int32 Idx) const;

	UPROPERTY()
	float TimeOfDay = 9.f;

	UPROPERTY()
	int32 DayCount = 0;

	FGameplayTag CurrentPhase;
};
