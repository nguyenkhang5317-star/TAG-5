// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

/**
 * Centralized native helpers for the project's Gameplay Tag taxonomy (§1.4, §18.2).
 *
 * Tags are authored in DefaultGameplayTags.ini / the Project Settings UI in the
 * editor. This header provides strongly-typed accessors so C++ and Blueprint
 * code share one source of truth and we avoid magic strings.
 *
 * Suggested taxonomy (create these in-editor):
 *   EC.District.CBD
 *   EC.District.Residential
 *   EC.District.Commercial
 *   EC.District.Industrial
 *   EC.District.Waterfront
 *   EC.District.Suburbs
 *   EC.Vehicle.Class.Sedan / SportSedan / Hatchback / SUV / Van
 *   EC.NPC.Role.Civilian / Vendor / Worker / Official / Contact
 *   EC.Mission.Type.Main / Side / Investigation / Driving / Social
 *   EC.Mission.State.Locked / Available / Active / Completed / Failed
 *   EC.Weather.Clear / Cloudy / Rain / HeavyRain / Fog / Storm
 *   EC.Time.Morning / Noon / Afternoon / Sunset / Night / LateNight
 *   EC.Interact.Converse / EnterVehicle / Door / Shop / Clue / Sit
 */
namespace ECTags
{
	// ---- Districts ----
	ECLIPSECITY_API FGameplayTag DistrictCBD();
	ECLIPSECITY_API FGameplayTag DistrictResidential();
	ECLIPSECITY_API FGameplayTag DistrictCommercial();
	ECLIPSECITY_API FGameplayTag DistrictIndustrial();
	ECLIPSECITY_API FGameplayTag DistrictWaterfront();
	ECLIPSECITY_API FGameplayTag DistrictSuburbs();

	// ---- Mission states ----
	ECLIPSECITY_API FGameplayTag MissionStateLocked();
	ECLIPSECITY_API FGameplayTag MissionStateAvailable();
	ECLIPSECITY_API FGameplayTag MissionStateActive();
	ECLIPSECITY_API FGameplayTag MissionStateCompleted();
	ECLIPSECITY_API FGameplayTag MissionStateFailed();

	// ---- Weather ----
	ECLIPSECITY_API FGameplayTag WeatherClear();
	ECLIPSECITY_API FGameplayTag WeatherRain();
	ECLIPSECITY_API FGameplayTag WeatherHeavyRain();
	ECLIPSECITY_API FGameplayTag WeatherFog();
	ECLIPSECITY_API FGameplayTag WeatherStorm();

	// ---- Interaction verbs ----
	ECLIPSECITY_API FGameplayTag InteractConverse();
	ECLIPSECITY_API FGameplayTag InteractEnterVehicle();
	ECLIPSECITY_API FGameplayTag InteractDoor();
	ECLIPSECITY_API FGameplayTag InteractClue();
	ECLIPSECITY_API FGameplayTag InteractSit();

	// Returns the district tag whose prefix matches InTag, or an empty tag.
	ECLIPSECITY_API FGameplayTag FindDistrictTag(const FGameplayTag& InTag);
}
