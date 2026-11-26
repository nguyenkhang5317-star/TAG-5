// Copyright Eclipse City Project. All Rights Reserved.

#include "Missions/ECMissionComponent.h"

#include "Missions/ECMissionManagerSubsystem.h"
#include "Core/ECEclipseGameInstance.h"
#include "EclipseCity.h"

#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

UEC_MissionComponent::UEC_MissionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(false);
}

void UEC_MissionComponent::BeginPlay()
{
	Super::BeginPlay();
	BindToManager();
}

void UEC_MissionComponent::BindToManager()
{
	if (UWorld* World = GetWorld())
	{
		if (UEC_MissionManagerSubsystem* Mgr = World->GetGameInstance()->GetSubsystem<UEC_MissionManagerSubsystem>())
		{
			Mgr->OnMissionStateChanged.AddDynamic(this, &UEC_MissionComponent::OnMissionTrackerChanged_Bind);
		}
	}
}

// Wrapper to forward the manager's 3-arg delegate to our 1-arg component delegate.
void UEC_MissionComponent::OnMissionTrackerChanged_Bind(FName MissionID, EECMissionState NewState, FName ObjectiveID)
{
	OnMissionTrackerChanged.Broadcast(MissionID);
}

void UEC_MissionComponent::CompleteObjective(FName MissionID, FName ObjectiveID)
{
	if (UWorld* World = GetWorld())
	{
		if (UEC_MissionManagerSubsystem* Mgr = World->GetGameInstance()->GetSubsystem<UEC_MissionManagerSubsystem>())
		{
			Mgr->CompleteObjective(MissionID, ObjectiveID);
		}
	}
}

EECMissionState UEC_MissionComponent::GetState(FName MissionID) const
{
	if (UWorld* World = GetWorld())
	{
		if (UEC_MissionManagerSubsystem* Mgr = World->GetGameInstance()->GetSubsystem<UEC_MissionManagerSubsystem>())
		{
			return Mgr->GetMissionState(MissionID);
		}
	}
	return EECMissionState::Locked;
}
