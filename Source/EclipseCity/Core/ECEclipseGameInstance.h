// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ECEclipseGameInstance.generated.h"

class UEC_SaveSubsystem;

/**
 * Project GameInstance.
 *
 * Owns cross-level, session-long concerns and the save subsystem (§17). It is
 * the natural home for the autosave trigger and for carrying story/relationship
 * state across map transitions (World Partition streaming keeps us in one
 * persistent level, but this still guards against unexpected teardown).
 */
UCLASS()
class ECLIPSECITY_API UECEclipseGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
	virtual void OnStart() override;
	virtual void Shutdown() override;

	/** Request an autosave at the next safe point (called by missions/story). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Save")
	void RequestAutosave();

	/** Access the save subsystem (created on demand). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Save")
	UEC_SaveSubsystem* GetSaveSubsystem() const { return SaveSubsystem; }

protected:
	UPROPERTY()
	TObjectPtr<UEC_SaveSubsystem> SaveSubsystem = nullptr;

	/** True once the player has reached a safe autosave checkpoint. */
	bool bPendingAutosave = false;
};
