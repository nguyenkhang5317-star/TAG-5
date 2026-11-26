// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ECMissionTypes.h"
#include "ECMissionManagerSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnMissionStateChanged, FName, MissionID, EECMissionState, NewState, FName, ObjectiveID);

/**
 * Authority over mission lifecycle (§13, §13.2). A UGameInstanceSubsystem so
 * mission progress survives level/streaming transitions. Holds the canonical
 * mission state map and exposes a clean state machine: Locked -> Available ->
 * Active -> (ObjectiveComplete) -> Completed / Failed.
 *
 * Missions are defined by UEC_MissionData assets; this subsystem only tracks state.
 */
UCLASS()
class ECLIPSECITY_API UEC_MissionManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Register a mission definition (called at startup from data registry). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Missions")
	void RegisterMission(UEC_MissionData* Definition);

	/** Make a mission Available (respecting its PrerequisiteFlag). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Missions")
	bool MakeAvailable(FName MissionID);

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Missions")
	bool ActivateMission(FName MissionID);

	/** Mark an objective complete; auto-completes mission if all done. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Missions")
	bool CompleteObjective(FName MissionID, FName ObjectiveID);

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Missions")
	bool FailMission(FName MissionID);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Eclipse City|Missions")
	EECMissionState GetMissionState(FName MissionID) const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Eclipse City|Missions")
	bool IsObjectiveComplete(FName MissionID, FName ObjectiveID) const;

	UPROPERTY(BlueprintAssignable, Category = "Eclipse City|Missions")
	FOnMissionStateChanged OnMissionStateChanged;

	/** Snapshot for save/load (mission ID -> state + objective completion). */
	void GetSaveData(TMap<FName, FECMissionInstance>& OutData) const { OutData = Instances; }
	void LoadSaveData(const TMap<FName, FECMissionInstance>& InData) { Instances = InData; }

protected:
	void SetState(FName MissionID, EECMissionState NewState, FName ObjectiveID = NAME_None);

	UPROPERTY()
	TMap<FName, TObjectPtr<UEC_MissionData>> Definitions;

	UPROPERTY()
	TMap<FName, FECMissionInstance> Instances;
};
