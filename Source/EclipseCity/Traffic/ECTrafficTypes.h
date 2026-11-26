// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ECTrafficTypes.generated.h"

UENUM(BlueprintType)
enum class EECTrafficRoadType : uint8
{
	MainRoad		UMETA(DisplayName = "Main Road"),
	Secondary		UMETA(DisplayName = "Secondary"),
	Residential		UMETA(DisplayName = "Residential"),
	OneWay			UMETA(DisplayName = "One Way")
};

/**
 * A node in the traffic road graph (§10.1). Stored positions/connections must
 * agree with the visible roads (§3.3). Used by both near (Chaos) and far
 * (simplified) traffic simulation (§10.2).
 */
USTRUCT(BlueprintType)
struct FECTrafficNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic")
	FVector Location = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic")
	TArray<int32> Connections;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic")
	uint8 LaneCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic")
	float SpeedLimit = 900.f; // cm/s

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic")
	EECTrafficRoadType RoadType = EECTrafficRoadType::Secondary;
};
