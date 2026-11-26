// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Missions/ECMissionTypes.h"
#include "ECSaveGame.generated.h"

/**
 * Serialized save payload (§17). Stores only compact, meaningful state — not
 * transient world objects. Versioned so older saves can be migrated/rejected
 * safely (§17: handle version mismatch, corrupt data, missing assets).
 */
UCLASS()
class ECLIPSECITY_API UECSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	/** Bump this when the save schema changes. */
	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 SaveVersion = 1;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	FString SlotName;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 UserIndex = 0;

	// ---- World ----
	UPROPERTY(VisibleAnywhere, Category = "Save")
	float TimeOfDay = 9.f;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 DayCount = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	FString ActiveWeatherTag;

	// ---- Story ----
	UPROPERTY(VisibleAnywhere, Category = "Save")
	TMap<FString, int32> StoryFlags;

	// ---- Missions ----
	UPROPERTY(VisibleAnywhere, Category = "Save")
	TMap<FName, FECMissionInstance> MissionStates;
};
