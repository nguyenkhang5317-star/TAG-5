// Copyright Eclipse City Project. All Rights Reserved.

#include "Missions/ECMissionManagerSubsystem.h"

#include "Missions/ECMissionData.h"
#include "Story/ECStoryFlagsSubsystem.h"
#include "EclipseCity.h"

void UEC_MissionManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// Story flags subsystem is needed to evaluate prerequisites/completion flags.
	Collection.InitializeDependency(UEC_StoryFlagsSubsystem::StaticClass());
}

void UEC_MissionManagerSubsystem::RegisterMission(UEC_MissionData* Definition)
{
	if (!Definition || Definition->MissionID.IsNone())
	{
		return;
	}
	Definitions.FindOrAdd(Definition->MissionID) = Definition;
	FECMissionInstance& Inst = Instances.FindOrAdd(Definition->MissionID);
	Inst.MissionID = Definition->MissionID;
	Inst.State = EECMissionState::Locked;
	Inst.ObjectiveCompletion.SetNum(Definition->Objectives.Num());
}

bool UEC_MissionManagerSubsystem::MakeAvailable(FName MissionID)
{
	UEC_MissionData* Def = Definitions.FindRef(MissionID);
	if (!Def)
	{
		return false;
	}
	FECMissionInstance& Inst = Instances.FindOrAdd(MissionID);
	if (Inst.State != EECMissionState::Locked)
	{
		return true;
	}
	// Respect prerequisite story flag.
	if (Def->PrerequisiteFlag.IsValid())
	{
		if (UEC_StoryFlagsSubsystem* Flags = GetGameInstance()->GetSubsystem<UEC_StoryFlagsSubsystem>())
		{
			if (!Flags->HasFlag(Def->PrerequisiteFlag))
			{
				return false;
			}
		}
	}
	SetState(MissionID, EECMissionState::Available);
	return true;
}

bool UEC_MissionManagerSubsystem::ActivateMission(FName MissionID)
{
	UEC_MissionData* Def = Definitions.FindRef(MissionID);
	if (!Def)
	{
		return false;
	}
	FECMissionInstance& Inst = Instances.FindOrAdd(MissionID);
	if (Inst.State != EECMissionState::Available)
	{
		return false;
	}
	SetState(MissionID, EECMissionState::Active);
	if (Def->StartFlag.IsValid())
	{
		if (UEC_StoryFlagsSubsystem* Flags = GetGameInstance()->GetSubsystem<UEC_StoryFlagsSubsystem>())
		{
			Flags->SetFlag(Def->StartFlag);
		}
	}
	return true;
}

bool UEC_MissionManagerSubsystem::CompleteObjective(FName MissionID, FName ObjectiveID)
{
	UEC_MissionData* Def = Definitions.FindRef(MissionID);
	if (!Def)
	{
		return false;
	}
	FECMissionInstance& Inst = Instances.FindOrAdd(MissionID);
	if (Inst.State != EECMissionState::Active)
	{
		return false;
	}

	int32 Idx = Def->Objectives.IndexOfByPredicate([&](const FECMissionObjective& O) { return O.ObjectiveID == ObjectiveID; });
	if (Idx == INDEX_NONE)
	{
		return false;
	}
	Inst.ObjectiveCompletion[Idx] = true;
	SetState(MissionID, EECMissionState::ObjectiveComplete, ObjectiveID);

	// Auto-complete the mission if all objectives are done.
	const bool bAllDone = Inst.ObjectiveCompletion.ContainsByPredicate([](bool b) { return !b; }) == false;
	if (bAllDone && Def->Objectives.Num() > 0)
	{
		for (const FGameplayTag& Flag : Def->OnCompleteSetFlags)
		{
			if (UEC_StoryFlagsSubsystem* Flags = GetGameInstance()->GetSubsystem<UEC_StoryFlagsSubsystem>())
			{
				Flags->SetFlag(Flag);
			}
		}
		SetState(MissionID, EECMissionState::Completed);
	}
	return true;
}

bool UEC_MissionManagerSubsystem::FailMission(FName MissionID)
{
	FECMissionInstance& Inst = Instances.FindOrAdd(MissionID);
	if (Inst.State == EECMissionState::Completed)
	{
		return false;
	}
	SetState(MissionID, EECMissionState::Failed);
	return true;
}

EECMissionState UEC_MissionManagerSubsystem::GetMissionState(FName MissionID) const
{
	if (const FECMissionInstance* Inst = Instances.Find(MissionID))
	{
		return Inst->State;
	}
	return EECMissionState::Locked;
}

bool UEC_MissionManagerSubsystem::IsObjectiveComplete(FName MissionID, FName ObjectiveID) const
{
	const UEC_MissionData* Def = Definitions.FindRef(MissionID);
	const FECMissionInstance* Inst = Instances.Find(MissionID);
	if (!Def || !Inst)
	{
		return false;
	}
	const int32 Idx = Def->Objectives.IndexOfByPredicate([&](const FECMissionObjective& O) { return O.ObjectiveID == ObjectiveID; });
	return (Idx != INDEX_NONE) ? Inst->ObjectiveCompletion[Idx] : false;
}

void UEC_MissionManagerSubsystem::SetState(FName MissionID, EECMissionState NewState, FName ObjectiveID)
{
	FECMissionInstance& Inst = Instances.FindOrAdd(MissionID);
	Inst.State = NewState;
	OnMissionStateChanged.Broadcast(MissionID, NewState, ObjectiveID);
	UE_LOG(LogECMission, Log, TEXT("Mission %s -> %s (obj: %s)"),
		*MissionID.ToString(), *UEnum::GetValueAsString(NewState), *ObjectiveID.ToString());
}
