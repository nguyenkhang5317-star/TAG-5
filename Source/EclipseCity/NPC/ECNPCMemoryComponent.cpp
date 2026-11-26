// Copyright Eclipse City Project. All Rights Reserved.

#include "NPC/ECNPCMemoryComponent.h"

#include "EclipseCity.h"

UECNPCMemoryComponent::UECNPCMemoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(false);
}

void UECNPCMemoryComponent::RememberShortTerm(const FText& Description, float Importance, float CurrentTimeOfDay)
{
	FECNPCShortTermMemory Mem;
	Mem.Description = Description;
	Mem.Importance = FMath::Clamp(Importance, 0.f, 1.f);
	Mem.RecordedAtHour = CurrentTimeOfDay;
	ShortTermMemories.Add(Mem);

	// Enforce bounded memory: drop least-important when over cap.
	if (ShortTermMemories.Num() > MaxShortTerm)
	{
		int32 LowestIdx = 0;
		float Lowest = ShortTermMemories[0].Importance;
		for (int32 i = 1; i < ShortTermMemories.Num(); ++i)
		{
			if (ShortTermMemories[i].Importance < Lowest)
			{
				Lowest = ShortTermMemories[i].Importance;
				LowestIdx = i;
			}
		}
		ShortTermMemories.RemoveAt(LowestIdx);
	}
}

void UECNPCMemoryComponent::RememberLongTerm(FName EventID, const FText& Description)
{
	if (HasLongTermMemory(EventID))
	{
		return;
	}
	FECNPCLongTermMemory Mem;
	Mem.EventID = EventID;
	Mem.Description = Description;
	LongTermMemories.Add(Mem);
}

bool UECNPCMemoryComponent::HasLongTermMemory(FName EventID) const
{
	return LongTermMemories.ContainsByPredicate([&](const FECNPCLongTermMemory& M) { return M.EventID == EventID; });
}

void UECNPCMemoryComponent::ModifyRelationship(FName OtherID, float Delta)
{
	if (OtherID.IsNone())
	{
		return;
	}
	float& Val = Relationships.FindOrAdd(OtherID, 0.f);
	Val = FMath::Clamp(Val + Delta, -1.f, 1.f);
}

float UECNPCMemoryComponent::GetRelationship(FName OtherID) const
{
	const float* Val = Relationships.Find(OtherID);
	return Val ? *Val : 0.f;
}

void UECNPCMemoryComponent::DecayShortTerm(float CurrentTimeOfDay, float DecayPerHour)
{
	for (int32 i = ShortTermMemories.Num() - 1; i >= 0; --i)
	{
		const float Elapsed = FMath::Abs(CurrentTimeOfDay - ShortTermMemories[i].RecordedAtHour);
		ShortTermMemories[i].Importance = FMath::Max(0.f, ShortTermMemories[i].Importance - Elapsed * DecayPerHour);
		if (ShortTermMemories[i].Importance <= 0.01f)
		{
			ShortTermMemories.RemoveAt(i);
		}
	}
}
