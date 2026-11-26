// Copyright Eclipse City Project. All Rights Reserved.

#include "World/ECWorldTimeSubsystem.h"

#include "Core/ECGameState.h"
#include "EclipseCity.h"

#include "Engine/World.h"
#include "GameplayTagsManager.h"

TStatId UECWorldTimeSubsystem::GetStatId() const
{
	return TStatId::CreateStatIdString(TEXT("UECWorldTimeSubsystem"));
}

namespace
{
	// Phase index -> EC.Time.* tag. Indices: 0 Morning, 1 Noon, 2 Afternoon,
	// 3 Sunset, 4 Night, 5 LateNight. Mirrored by MakeTimeTag below.
	FGameplayTag ECGetTimeTag(int32 Idx)
	{
		static const TArray<FName> Names =
		{
			FName("EC.Time.Morning"), FName("EC.Time.Noon"), FName("EC.Time.Afternoon"),
			FName("EC.Time.Sunset"), FName("EC.Time.Night"), FName("EC.Time.LateNight")
		};
		const int32 Clamped = FMath::Clamp(Idx, 0, Names.Num() - 1);
		return UGameplayTagsManager::Get().AddNativeGameplayTag(Names[Clamped], FString());
	}

	int32 ECPhaseIndexForHour(float Hour)
	{
		if (Hour >= 5.f && Hour < 11.f)		return 0;
		if (Hour >= 11.f && Hour < 14.f)	return 1;
		if (Hour >= 14.f && Hour < 17.f)	return 2;
		if (Hour >= 17.f && Hour < 20.f)	return 3;
		if (Hour >= 20.f && Hour < 24.f)	return 4;
		return 5;
	}
}

void UECWorldTimeSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	CurrentPhase = GetCurrentPhaseTag();
}

void UECWorldTimeSubsystem::Tick(float DeltaTime)
{
	// Advance time: 24h spread across DayLengthMinutes real minutes.
	if (DayLengthMinutes > 0.f)
	{
		const float HoursPerRealSecond = 24.f / (DayLengthMinutes * 60.f);
		const float Prev = TimeOfDay;
		TimeOfDay += HoursPerRealSecond * DeltaTime;
		if (TimeOfDay >= 24.f)
		{
			TimeOfDay -= 24.f;
			DayCount++;
		}
		// Broadcast only when the displayed minute changes to avoid spam.
		if (FMath::FloorToInt(Prev * 60.f) != FMath::FloorToInt(TimeOfDay * 60.f))
		{
			BroadcastTime();
		}
	}
}

void UECWorldTimeSubsystem::BroadcastTime()
{
	OnTimeOfDayChanged.Broadcast(TimeOfDay, DayCount);

	// Keep the replicated GameState in sync (authoritative on server/single-player).
	if (UWorld* World = GetWorld())
	{
		if (AECGameState* GS = World->GetGameState<AECGameState>())
		{
			GS->SetTimeOfDayReplicated(TimeOfDay);
		}
	}
	UpdatePhase();
}

void UECWorldTimeSubsystem::UpdatePhase()
{
	const FGameplayTag NewPhase = GetCurrentPhaseTag();
	if (NewPhase != CurrentPhase)
	{
		CurrentPhase = NewPhase;
		OnDayPhaseChanged.Broadcast(CurrentPhase);
	}
}

FGameplayTag UECWorldTimeSubsystem::GetCurrentPhaseTag() const
{
	return ECGetTimeTag(ECPhaseIndexForHour(TimeOfDay));
}

FGameplayTag UECWorldTimeSubsystem::MakeTimeTag(int32 Idx) const
{
	return ECGetTimeTag(Idx);
}
