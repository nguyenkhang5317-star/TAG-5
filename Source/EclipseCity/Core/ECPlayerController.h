// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ECPlayerController.generated.h"

class UECInputConfig;
class UEnhancedInputLocalPlayerSubsystem;
class AECPlayerCharacter;

/**
 * Player controller for Eclipse City.
 *
 * Responsibilities (kept focused, §1.5):
 *  - Set up Enhanced Input: add the default mapping context on possession.
 *  - Bind input actions to the possessed pawn / camera / interaction.
 *  - Drive pause + map toggles (which open UMG widgets).
 *  - Mediate vehicle entry/exit possession hand-off to AECVehicleController.
 *
 * It does NOT implement movement physics, vehicle tuning, or mission logic.
 */
UCLASS(Blueprintable)
class ECLIPSECITY_API AECPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AECPlayerController();

	// ---- APlayerController interface ----
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void SetupInputComponent() override;
	// --------------------------------

	/** Data asset describing the input mapping context + actions (editor asset). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|Input")
	TSoftObjectPtr<UECInputConfig> InputConfigAsset;

	/** Opens/closes the pause menu (UMG). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|UI")
	void TogglePauseMenu();

	/** Opens/closes the map widget (UMG). */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|UI")
	void ToggleMap();

protected:
	// Input action handlers (bound in SetupInputComponent).
	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleSprint(const FInputActionValue& Value);
	void HandleJump(const FInputActionValue& Value);
	void HandleInteract(const FInputActionValue& Value);
	void HandleEnterVehicle(const FInputActionValue& Value);
	void HandleExitVehicle(const FInputActionValue& Value);
	void HandlePause(const FInputActionValue& Value);
	void HandleMap(const FInputActionValue& Value);
	void HandleCameraMode(const FInputActionValue& Value);

	/** Loads + caches the input config data asset. */
	UECInputConfig* GetInputConfig();

private:
	UPROPERTY()
	TObjectPtr<UECInputConfig> CachedInputConfig = nullptr;

	bool bIsMapOpen = false;
	bool bIsPaused = false;
};
