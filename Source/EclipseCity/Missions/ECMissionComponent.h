// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ECMissionTypes.h"
#include "ECMissionComponent.generated.h"

class APawn;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMissionTrackerChanged, FName, MissionID);

/**
 * Thin, player-owned client for the mission system (§13). Delegates all
 * authoritative state to UEC_MissionManagerSubsystem (a GameInstanceSubsystem) and
 * surfaces changes to the HUD/UI. Also exposes helpers the player triggers from
 * interactions (e.g. "examine clue" completes an objective via a story flag).
 *
 * Kept separate from GameMode/PlayerController per §1.5 (no logic dumping).
 */
UCLASS(ClassGroup = (EclipseCity), meta = (BlueprintSpawnableComponent))
class ECLIPSECITY_API UEC_MissionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEC_MissionComponent();

	/** Attempt to complete an objective for an active mission (idempotent). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Missions")
	void CompleteObjective(FName MissionID, FName ObjectiveID);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Eclipse City|Missions")
	EECMissionState GetState(FName MissionID) const;

	UPROPERTY(BlueprintAssignable, Category = "Eclipse City|Missions")
	FOnMissionTrackerChanged OnMissionTrackerChanged;

protected:
	virtual void BeginPlay() override;
	void BindToManager();

	UFUNCTION()
	void OnMissionTrackerChanged_Bind(FName MissionID, EECMissionState NewState, FName ObjectiveID);
};
