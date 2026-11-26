// Copyright Eclipse City Project. All Rights Reserved.

#include "Story/ECStoryFlagsSubsystem.h"

#include "EclipseCity.h"

void UEC_StoryFlagsSubsystem::SetFlag(const FGameplayTag& Flag, int32 Value)
{
	if (!Flag.IsValid())
	{
		return;
	}
	Flags.FindOrAdd(Flag) = Value;
	OnStoryFlagChanged.Broadcast(Flag, Value);
}

bool UEC_StoryFlagsSubsystem::HasFlag(const FGameplayTag& Flag) const
{
	const int32* V = Flags.Find(Flag);
	return V && *V > 0;
}

void UEC_StoryFlagsSubsystem::InitializeStoryFlags()
{
	// Story flags begin empty; missions/dialogue set them at runtime. This hook
	// exists for future seeding of baseline narrative state.
}

int32 UEC_StoryFlagsSubsystem::GetFlag(const FGameplayTag& Flag) const
{
	const int32* V = Flags.Find(Flag);
	return V ? *V : 0;
}

void UEC_StoryFlagsSubsystem::GetSaveData(TMap<FString, int32>& Out) const
{
	Out.Reset();
	for (const TPair<FGameplayTag, int32>& Pair : Flags)
	{
		Out.Add(Pair.Key.ToString(), Pair.Value);
	}
}

void UEC_StoryFlagsSubsystem::LoadSaveData(const TMap<FString, int32>& In)
{
	Flags.Reset();
	for (const TPair<FString, int32>& Pair : In)
	{
		FGameplayTag Tag = FGameplayTag::RequestGameplayTag(FName(*Pair.Key), false);
		if (Tag.IsValid())
		{
			Flags.Add(Tag, Pair.Value);
		}
	}
}
