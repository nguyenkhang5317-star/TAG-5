// Copyright Eclipse City Project. All Rights Reserved.

#include "Utilities/ECTags.h"

#include "GameplayTagsManager.h"

namespace
{
	// Lazily register + cache native gameplay tags so C++ always has a valid tag
	// even before the editor has written DefaultGameplayTags.ini. Registration is
	// idempotent per-name via the cache.
	TMap<FName, FGameplayTag> GTagCache;

	FGameplayTag GetOrRegister(const FName& TagName)
	{
		if (const FGameplayTag* Cached = GTagCache.Find(TagName))
		{
			return *Cached;
		}
		FGameplayTag Tag = UGameplayTagsManager::Get().AddNativeGameplayTag(TagName, FString());
		GTagCache.Add(TagName, Tag);
		return Tag;
	}
}

// ---- Districts ----
FGameplayTag ECTags::DistrictCBD()          { return GetOrRegister(FName("EC.District.CBD")); }
FGameplayTag ECTags::DistrictResidential()  { return GetOrRegister(FName("EC.District.Residential")); }
FGameplayTag ECTags::DistrictCommercial()   { return GetOrRegister(FName("EC.District.Commercial")); }
FGameplayTag ECTags::DistrictIndustrial()   { return GetOrRegister(FName("EC.District.Industrial")); }
FGameplayTag ECTags::DistrictWaterfront()   { return GetOrRegister(FName("EC.District.Waterfront")); }
FGameplayTag ECTags::DistrictSuburbs()      { return GetOrRegister(FName("EC.District.Suburbs")); }

// ---- Mission states ----
FGameplayTag ECTags::MissionStateLocked()     { return GetOrRegister(FName("EC.Mission.State.Locked")); }
FGameplayTag ECTags::MissionStateAvailable()  { return GetOrRegister(FName("EC.Mission.State.Available")); }
FGameplayTag ECTags::MissionStateActive()     { return GetOrRegister(FName("EC.Mission.State.Active")); }
FGameplayTag ECTags::MissionStateCompleted()  { return GetOrRegister(FName("EC.Mission.State.Completed")); }
FGameplayTag ECTags::MissionStateFailed()     { return GetOrRegister(FName("EC.Mission.State.Failed")); }

// ---- Weather ----
FGameplayTag ECTags::WeatherClear()      { return GetOrRegister(FName("EC.Weather.Clear")); }
FGameplayTag ECTags::WeatherRain()       { return GetOrRegister(FName("EC.Weather.Rain")); }
FGameplayTag ECTags::WeatherHeavyRain()  { return GetOrRegister(FName("EC.Weather.HeavyRain")); }
FGameplayTag ECTags::WeatherFog()        { return GetOrRegister(FName("EC.Weather.Fog")); }
FGameplayTag ECTags::WeatherStorm()      { return GetOrRegister(FName("EC.Weather.Storm")); }

// ---- Interaction verbs ----
FGameplayTag ECTags::InteractConverse()     { return GetOrRegister(FName("EC.Interact.Converse")); }
FGameplayTag ECTags::InteractEnterVehicle() { return GetOrRegister(FName("EC.Interact.EnterVehicle")); }
FGameplayTag ECTags::InteractDoor()        { return GetOrRegister(FName("EC.Interact.Door")); }
FGameplayTag ECTags::InteractClue()        { return GetOrRegister(FName("EC.Interact.Clue")); }
FGameplayTag ECTags::InteractSit()         { return GetOrRegister(FName("EC.Interact.Sit")); }

FGameplayTag ECTags::FindDistrictTag(const FGameplayTag& InTag)
{
	static const TArray<TFunction<FGameplayTag()>> DistrictGetters =
	{
		DistrictCBD, DistrictResidential, DistrictCommercial,
		DistrictIndustrial, DistrictWaterfront, DistrictSuburbs
	};

	for (const TFunction<FGameplayTag()>& Getter : DistrictGetters)
	{
		const FGameplayTag District = Getter();
		if (InTag.MatchesTag(District))
		{
			return District;
		}
	}
	return FGameplayTag();
}
