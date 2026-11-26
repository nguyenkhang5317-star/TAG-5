// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "ECStoryFlagsSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStoryFlagChanged, FGameplayTag, Flag, int32, NewValue);

/**
 * Persistent narrative state (§12.6, §13). Story flags are GameplayTags with an
 * integer value (0 = unset/false, >0 = set, can also count decisions). This is
 * the single source of truth for player choices and story progression, and is
 * included in the save data (§17).
 */
UCLASS()
class ECLIPSECITY_API UEC_StoryFlagsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Set a flag to a value (default 1). Overwrites previous value. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Story")
	void SetFlag(const FGameplayTag& Flag, int32 Value = 1);

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Story")
	void ClearFlag(const FGameplayTag& Flag) { Flags.Remove(Flag); OnStoryFlagChanged.Broadcast(Flag, 0); }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Eclipse City|Story")
	bool HasFlag(const FGameplayTag& Flag) const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Eclipse City|Story")
	int32 GetFlag(const FGameplayTag& Flag) const;

	UPROPERTY(BlueprintAssignable, Category = "Eclipse City|Story")
	FOnStoryFlagChanged OnStoryFlagChanged;

	/** Called from GameMode::StartPlay. Hook for seeding default/narrative flags. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Story")
	void InitializeStoryFlags();

	/** Snapshot/restore for save system. */
	void GetSaveData(TMap<FString, int32>& Out) const;
	void LoadSaveData(const TMap<FString, int32>& In);

protected:
	UPROPERTY()
	TMap<FGameplayTag, int32> Flags;
};
