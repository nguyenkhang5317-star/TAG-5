// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ECGameState.generated.h"

/**
 * Authoritative, replicated world state shared across the (single-player) session.
 *
 * Holds the small amount of state that must survive actor teardown or be shared
 * by many systems: the active weather tag, the current time-of-day, and the
 * active district. Kept minimal — detailed simulation lives in subsystems.
 */
UCLASS()
class ECLIPSECITY_API AECGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AECGameState();

	// ---- Replicated state ----
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** Current time of day in hours [0,24). Driven by ECWorldTimeSubsystem. */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Eclipse City|World")
	float TimeOfDay = 9.0f;

	/** Active weather GameplayTag (e.g. EC.Weather.Clear). */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Eclipse City|World")
	FGameplayTag ActiveWeatherTag;

	/** Active district GameplayTag under the player. */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Eclipse City|World")
	FGameplayTag ActiveDistrictTag;

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|World")
	void SetTimeOfDayReplicated(float InTime) { TimeOfDay = InTime; }

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|World")
	void SetActiveWeather(const FGameplayTag& InTag) { ActiveWeatherTag = InTag; }

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|World")
	void SetActiveDistrict(const FGameplayTag& InTag) { ActiveDistrictTag = InTag; }
};
