// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ECSaveSubsystem.generated.h"

class UECSaveGame;

/**
 * Reliable save/load (§17). Collects compact state from world + game-instance
 * subsystems, writes to a slot, and restores it. Handles version mismatch and
 * missing/corrupt data without crashing. Autosave is triggered by safe points.
 */
UCLASS()
class ECLIPSECITY_API UECSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Serialize current game state to disk. Returns success. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Save")
	bool SaveGame();

	/** Load and apply a save. Returns success. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Save")
	bool LoadGame();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Eclipse City|Save")
	bool HasSave() const;

	UPROPERTY(BlueprintReadWrite, Category = "Eclipse City|Save")
	FString SlotName = TEXT("EclipseCitySave");

protected:
	static constexpr int32 CurrentSaveVersion = 1;

	UPROPERTY()
	TObjectPtr<UECSaveGame> CachedSave = nullptr;
};
