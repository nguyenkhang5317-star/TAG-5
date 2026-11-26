// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ECScheduleTypes.h"
#include "ECNPCMemoryComponent.generated.h"

/** A single remembered event (bounded memory, §9.11). */
USTRUCT(BlueprintType)
struct FECNPCShortTermMemory
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Memory")
	FText Description;

	/** Game time (hours) when remembered. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Memory")
	float RecordedAtHour = 0.f;

	/** 0..1 importance; low-importance memories decay first. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Memory")
	float Importance = 0.5f;
};

USTRUCT(BlueprintType)
struct FECNPCLongTermMemory
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Memory")
	FName EventID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Memory")
	FText Description;
};

/**
 * Bounded memory + relationships + emotional state for important NPCs (§9.10-9.12).
 *
 * Memory is selectively persisted (short-term decays, long-term is curated). This
 * component is NOT added to Mass crowd members.
 */
UCLASS(ClassGroup = (EclipseCity), meta = (BlueprintSpawnableComponent))
class ECLIPSECITY_API UECNPCMemoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UECNPCMemoryComponent();

	/** Current emotional state (affects dialogue/animation). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC State")
	EECNPCStarredEmotion CurrentEmotion = EECNPCStarredEmotion::Calm;

	// ---- Short-term memory ----
	UFUNCTION(BlueprintCallable, Category = "NPC Memory")
	void RememberShortTerm(const FText& Description, float Importance, float CurrentTimeOfDay);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "NPC Memory")
	const TArray<FECNPCShortTermMemory>& GetShortTermMemories() const { return ShortTermMemories; }

	// ---- Long-term memory ----
	UFUNCTION(BlueprintCallable, Category = "NPC Memory")
	void RememberLongTerm(FName EventID, const FText& Description);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "NPC Memory")
	bool HasLongTermMemory(FName EventID) const;

	// ---- Relationships ----
	UFUNCTION(BlueprintCallable, Category = "NPC Relationships")
	void ModifyRelationship(FName OtherID, float Delta);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "NPC Relationships")
	float GetRelationship(FName OtherID) const;

	// ---- Decay ----
	UFUNCTION(BlueprintCallable, Category = "NPC Memory")
	void DecayShortTerm(float CurrentTimeOfDay, float DecayPerHour = 0.05f);

protected:
	UPROPERTY()
	TArray<FECNPCShortTermMemory> ShortTermMemories;

	UPROPERTY()
	TArray<FECNPCLongTermMemory> LongTermMemories;

	/** Other NPC/player IDs -> relationship value in [-1, 1]. */
	UPROPERTY()
	TMap<FName, float> Relationships;

	/** Cap to avoid unbounded growth (§9.11). */
	static constexpr int32 MaxShortTerm = 32;
};
