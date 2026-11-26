// Copyright Eclipse City Project. All Rights Reserved.

#include "World/ECWeatherSubsystem.h"

#include "Utilities/ECTags.h"
#include "Core/ECGameState.h"
#include "EclipseCity.h"

TStatId UECWeatherSubsystem::GetStatId() const
{
	return TStatId::CreateStatIdString(TEXT("UECWeatherSubsystem"));
}

void UECWeatherSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	CurrentWeather = ECTags::WeatherClear();
}

void UECWeatherSubsystem::Tick(float DeltaTime)
{
	// Smoothly approach target wetness so grip/VFX transition gradually (§11.2).
	Wetness = FMath::FInterpTo(Wetness, TargetWetness, DeltaTime, WeatherLerpSpeed);
}

void UECWeatherSubsystem::SetWeather(const FGameplayTag& WeatherTag)
{
	if (!WeatherTag.IsValid())
	{
		return;
	}
	CurrentWeather = WeatherTag;

	// Map weather -> target wetness. Clear/Cloudy dry; rain wet; storm very wet.
	if (WeatherTag == ECTags::WeatherClear() || WeatherTag == ECTags::WeatherFog())
	{
		TargetWetness = 0.f;
	}
	else if (WeatherTag == ECTags::WeatherRain())
	{
		TargetWetness = 0.5f;
	}
	else if (WeatherTag == ECTags::WeatherHeavyRain() || WeatherTag == ECTags::WeatherStorm())
	{
		TargetWetness = 1.f;
	}
	else
	{
		TargetWetness = 0.f;
	}

	// Replicate via GameState for consistency.
	if (UWorld* World = GetWorld())
	{
		if (AECGameState* GS = World->GetGameState<AECGameState>())
		{
			GS->SetActiveWeather(CurrentWeather);
		}
	}

	OnWeatherChanged.Broadcast(CurrentWeather);
	UE_LOG(LogECWorld, Log, TEXT("Weather set to %s (target wetness %.2f)"), *CurrentWeather.ToString(), TargetWetness);
}

float UECWeatherSubsystem::GetGripMultiplier() const
{
	// Linear from 1.0 (dry) down to 0.7 (fully wet). Tunable per-surface later via
	// Physical Materials (§7.6, §8.1).
	return FMath::Lerp(1.f, 0.7f, Wetness);
}
