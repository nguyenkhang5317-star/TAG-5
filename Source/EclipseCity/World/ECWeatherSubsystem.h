// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameplayTagContainer.h"
#include "ECWeatherSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeatherChanged, FGameplayTag, NewWeatherTag);

/**
 * Weather state + transitions (§11.1-11.2). Holds the active weather tag and a
 * continuous "wetness" value [0,1] used to modulate vehicle grip, reflections,
 * particle VFX and ambient audio. Transitions are smoothed so road grip does not
 * snap instantly (§11.2: avoid arbitrary physics changes).
 */
UCLASS()
class ECLIPSECITY_API UECWeatherSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Weather")
	void SetWeather(const FGameplayTag& WeatherTag);

	/** Ensures a valid initial weather state (clear) at session start. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Weather")
	void InitializeWeather() { SetWeather(ECTags::WeatherClear()); }

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Weather")
	FGameplayTag GetCurrentWeather() const { return CurrentWeather; }

	/** Wetness [0,1]: 0 dry, 1 storm. Drives tire grip + VFX intensity. */
	UFUNCTION(BlueprintPure, Category = "Eclipse City|Weather")
	float GetWetness() const { return Wetness; }

	/** Multiplier applied to vehicle tire friction in current conditions (≈0.7..1.0). */
	UFUNCTION(BlueprintPure, Category = "Eclipse City|Weather")
	float GetGripMultiplier() const;

	UPROPERTY(BlueprintAssignable, Category = "Eclipse City|Weather")
	FOnWeatherChanged OnWeatherChanged;

protected:
	UPROPERTY()
	FGameplayTag CurrentWeather;

	float Wetness = 0.f;
	float TargetWetness = 0.f;

	static constexpr float WeatherLerpSpeed = 0.05f;
};
