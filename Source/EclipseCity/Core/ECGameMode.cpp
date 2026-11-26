// Copyright Eclipse City Project. All Rights Reserved.

#include "Core/ECGameMode.h"

#include "Core/ECPlayerCharacter.h"
#include "Core/ECPlayerController.h"
#include "Vehicles/ECVehicleBase.h"
#include "World/ECWorldTimeSubsystem.h"
#include "World/ECWeatherSubsystem.h"
#include "World/ECWorldSimulationSubsystem.h"
#include "Traffic/ECTrafficSubsystem.h"
#include "Story/ECStoryFlagsSubsystem.h"
#include "EclipseCity.h"

#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

AECGameMode::AECGameMode()
{
	// Set default classes. In the editor, a Blueprint subclass of AECGameMode
	// overrides these with the actual authored assets (§13.2, §16).
	PlayerControllerClass = AECPlayerController::StaticClass();
	DefaultPawnClass = AECPlayerCharacter::StaticClass();
	HUDClass = nullptr; // UMG HUD composed at runtime (§16).
	bUseSeamlessTravel = false;
}

void AECGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	if (!ErrorMessage.IsEmpty())
	{
		UE_LOG(LogEclipseCity, Error, TEXT("AECGameMode::InitGame failed: %s"), *ErrorMessage);
	}
}

void AECGameMode::StartPlay()
{
	Super::StartPlay();

	// Initialize world-subsystem defaults from the game mode's configuration.
	if (UWorld* World = GetWorld())
	{
		if (UECWorldTimeSubsystem* Time = World->GetSubsystem<UECWorldTimeSubsystem>())
		{
			Time->SetTimeOfDay(InitialTimeOfDay);
		}
		if (UECWorldSimulationSubsystem* Sim = World->GetSubsystem<UECWorldSimulationSubsystem>())
		{
			Sim->BeginWorldSimulation();
		}
		if (UECWeatherSubsystem* Weather = World->GetSubsystem<UECWeatherSubsystem>())
		{
			Weather->InitializeWeather();
		}
		if (UECTrafficSubsystem* Traffic = World->GetSubsystem<UECTrafficSubsystem>())
		{
			Traffic->InitializeTraffic();
		}
		if (UECStoryFlagsSubsystem* Story = World->GetSubsystem<UECStoryFlagsSubsystem>())
		{
			Story->InitializeStoryFlags();
		}
	}

	SpawnInitialVehicle();
	UE_LOG(LogEclipseCity, Log, TEXT("AECGameMode::StartPlay complete."));
}

void AECGameMode::HandleMatchHasStarted()
{
	Super::HandleMatchHasStarted();
}

void AECGameMode::SpawnInitialVehicle()
{
	if (!DefaultVehicleClass || !GetWorld())
	{
		return;
	}

	// Spawn offset from the player start so the car is reachable but not on top
	// of the player. Real navigation-aware placement is done in-editor (§7.9).
	FVector SpawnLoc = FVector::ZeroVector;
	FRotator SpawnRot = FRotator::ZeroRotator;
	bool bFound = false;

	for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
	{
		SpawnLoc = It->GetActorLocation() + FVector(300.f, 0.f, 0.f);
		SpawnRot = It->GetActorRotation();
		bFound = true;
		break;
	}

	if (bFound)
	{
		GetWorld()->SpawnActor<AECVehicleBase>(DefaultVehicleClass, SpawnLoc, SpawnRot);
	}
}
