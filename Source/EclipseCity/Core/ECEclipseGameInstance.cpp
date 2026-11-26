// Copyright Eclipse City Project. All Rights Reserved.

#include "Core/ECEclipseGameInstance.h"

#include "Save/ECSaveSubsystem.h"
#include "EclipseCity.h"

void UECEclipseGameInstance::Init()
{
	Super::Init();

	// Create the save subsystem once for the session.
	if (!SaveSubsystem)
	{
		SaveSubsystem = NewObject<UEC_SaveSubsystem>(this, UEC_SaveSubsystem::StaticClass());
	}
	UE_LOG(LogEclipseCity, Log, TEXT("EclipseGameInstance initialized."));
}

void UECEclipseGameInstance::OnStart()
{
	Super::OnStart();
}

void UECEclipseGameInstance::Shutdown()
{
	// Flush any pending save before teardown.
	if (SaveSubsystem && bPendingAutosave)
	{
		SaveSubsystem->SaveGame();
	}
	Super::Shutdown();
}

void UECEclipseGameInstance::RequestAutosave()
{
	bPendingAutosave = true;
	if (SaveSubsystem)
	{
		UE_LOG(LogEclipseCity, Log, TEXT("Autosave requested."));
	}
}
