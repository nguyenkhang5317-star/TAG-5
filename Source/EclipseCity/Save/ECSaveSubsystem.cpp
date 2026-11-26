// Copyright Eclipse City Project. All Rights Reserved.

#include "Save/ECSaveSubsystem.h"

#include "Save/ECSaveGame.h"
#include "World/ECWorldTimeSubsystem.h"
#include "World/ECWeatherSubsystem.h"
#include "Story/ECStoryFlagsSubsystem.h"
#include "Missions/ECMissionManagerSubsystem.h"
#include "EclipseCity.h"

#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

void UECSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Collection.InitializeDependency(UEC_StoryFlagsSubsystem::StaticClass());
	Collection.InitializeDependency(UEC_MissionManagerSubsystem::StaticClass());
}

bool UECSaveSubsystem::SaveGame()
{
	UECSaveGame* Save = Cast<UECSaveGame>(UGameplayStatics::CreateSaveGameObject(UECSaveGame::StaticClass()));
	if (!Save)
	{
		UE_LOG(LogECSave, Error, TEXT("Failed to create save object."));
		return false;
	}

	Save->SaveVersion = CurrentSaveVersion;
	Save->SlotName = SlotName;

	// World time.
	if (UWorld* World = GetGameInstance()->GetWorld())
	{
		if (UECWorldTimeSubsystem* T = World->GetSubsystem<UECWorldTimeSubsystem>())
		{
			Save->TimeOfDay = T->GetTimeOfDay();
			Save->DayCount = T->GetDayCount();
		}
		if (UECWeatherSubsystem* W = World->GetSubsystem<UECWeatherSubsystem>())
		{
			Save->ActiveWeatherTag = W->GetCurrentWeather().ToString();
		}
	}

	// Story flags.
	if (UEC_StoryFlagsSubsystem* Flags = GetGameInstance()->GetSubsystem<UEC_StoryFlagsSubsystem>())
	{
		Flags->GetSaveData(Save->StoryFlags);
	}

	// Missions.
	if (UEC_MissionManagerSubsystem* Missions = GetGameInstance()->GetSubsystem<UEC_MissionManagerSubsystem>())
	{
		Missions->GetSaveData(Save->MissionStates);
	}

	const bool bSuccess = UGameplayStatics::SaveGameToSlot(Save, SlotName, 0);
	if (bSuccess)
	{
		CachedSave = Save;
		UE_LOG(LogECSave, Log, TEXT("Game saved to slot '%s'."), *SlotName);
	}
	else
	{
		UE_LOG(LogECSave, Error, TEXT("SaveGameToSlot failed for slot '%s'."), *SlotName);
	}
	return bSuccess;
}

bool UECSaveSubsystem::LoadGame()
{
	if (!UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		UE_LOG(LogECSave, Warning, TEXT("No save found in slot '%s'."), *SlotName);
		return false;
	}

	UECSaveGame* Save = Cast<UECSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
	if (!Save)
	{
		UE_LOG(LogECSave, Error, TEXT("LoadGameFromSlot returned null/corrupt data."));
		return false;
	}

	if (Save->SaveVersion != CurrentSaveVersion)
	{
		UE_LOG(LogECSave, Warning, TEXT("Save version mismatch (%d vs %d); refusing to load."),
			Save->SaveVersion, CurrentSaveVersion);
		return false;
	}

	CachedSave = Save;

	// Restore world time.
	if (UWorld* World = GetGameInstance()->GetWorld())
	{
		if (UECWorldTimeSubsystem* T = World->GetSubsystem<UECWorldTimeSubsystem>())
		{
			T->SetTimeOfDay(Save->TimeOfDay);
		}
		if (UECWeatherSubsystem* W = World->GetSubsystem<UECWeatherSubsystem>())
		{
			W->SetWeather(FGameplayTag::RequestGameplayTag(FName(*Save->ActiveWeatherTag), false));
		}
	}

	if (UEC_StoryFlagsSubsystem* Flags = GetGameInstance()->GetSubsystem<UEC_StoryFlagsSubsystem>())
	{
		Flags->LoadSaveData(Save->StoryFlags);
	}
	if (UEC_MissionManagerSubsystem* Missions = GetGameInstance()->GetSubsystem<UEC_MissionManagerSubsystem>())
	{
		Missions->LoadSaveData(Save->MissionStates);
	}

	UE_LOG(LogECSave, Log, TEXT("Game loaded from slot '%s'."), *SlotName);
	return true;
}

bool UECSaveSubsystem::HasSave() const
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, 0);
}
