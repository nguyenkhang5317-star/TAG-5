// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ECGameMode.generated.h"

class AECPlayerCharacter;
class AECPlayerController;
class AECVehicleBase;

/**
 * Top-level game mode for Eclipse City.
 *
 * Responsibilities (kept thin per §1.5 / §18.1):
 *  - Wire the default PlayerController / PlayerCharacter / HUD classes.
 *  - Drive match/round setup and the initial spawn.
 *  - Coordinate one-time world-subsystem startup (time, weather, traffic,
 *    world simulation, story flags) via the GameInstance.
 *
 * It deliberately does NOT contain vehicle tuning, NPC AI, mission logic, or
 * save/load — those live in their own components/subsystems.
 */
UCLASS(Blueprintable)
class ECLIPSECITY_API AECGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AECGameMode();

	// ---- AGameModeBase interface ----
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void StartPlay() override;
	virtual void HandleMatchHasStarted() override;
	// --------------------------------

	/** Default pawn to spawn for the local player. Set in Blueprint subclass. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|Classes")
	TSubclassOf<AECPlayerCharacter> DefaultPlayerCharacterClass;

	/** Default vehicle spawned near the player at game start (vertical slice). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|Classes")
	TSubclassOf<AECVehicleBase> DefaultVehicleClass;

	/** World time-of-day at session start, in hours [0..24). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|World")
	float InitialTimeOfDay = 9.0f;

protected:
	/** Spawn the player's starting vehicle a short distance from the spawn. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City")
	void SpawnInitialVehicle();
};
