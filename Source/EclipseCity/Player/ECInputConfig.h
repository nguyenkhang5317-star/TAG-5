// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "InputAction.h"
#include "ECInputConfig.generated.h"

class UInputMappingContext;

/**
 * Lyra-style input configuration data asset (§16.2).
 *
 * Holds the default Input Mapping Context plus the individual Input Actions the
 * game binds. Designers create the IMC and IA_* assets in the editor and fill
 * this data asset; code reads from it so re-mapping never requires a recompile.
 *
 * Required assets to author in-editor (BLOCKED in this sandbox):
 *   /Game/Input/IMC_EC_Default
 *   /Game/Input/IA_Move, IA_Look, IA_Sprint, IA_Jump, IA_Interact,
 *   IA_EnterVehicle, IA_ExitVehicle, IA_Pause, IA_Map, IA_CameraMode
 *   /Game/Data/DA_InputConfig (this asset)
 */
UCLASS(BlueprintType)
class ECLIPSECITY_API UECInputConfig : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Input Mapping Context applied on possess. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> EnterVehicleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ExitVehicleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MapAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> CameraModeAction;

	// ---- Vehicle driving actions (bound by AECVehicleBase when at the wheel) ----
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Vehicle")
	TObjectPtr<UInputAction> ThrottleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Vehicle")
	TObjectPtr<UInputAction> SteerAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Vehicle")
	TObjectPtr<UInputAction> BrakeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Vehicle")
	TObjectPtr<UInputAction> HandbrakeAction;

#if WITH_EDITORONLY_DATA
	/** Asset registry identity. */
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("ECInputConfig", GetFName());
	}
#endif
};
