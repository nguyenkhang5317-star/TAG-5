// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ECPlayerCharacter.generated.h"

class UECInteractionComponent;
class UCameraComponent;
class USpringArmComponent;
class AECVehicleBase;

/**
 * Third-person player protagonist (§2.2, §6).
 *
 * Responsibilities (kept focused — animation/visuals live in Blueprints/Assets):
 *  - Owns the spring-arm + camera rig and supports multiple camera modes.
 *  - Translates Enhanced Input (move/look/sprint) into CharacterMovement.
 *  - Hosts the interaction component (§14).
 *  - Detects and enters nearby vehicles (§7.9).
 *
 * This class is the C++ movement/camera/interaction shell; the actual skeletal
 * mesh, animation blueprint (Motion Matching / IK Rig), and IK foot-placement
 * are authored on the Blueprint subclass (BLOCKED editor assets).
 */
UCLASS(Blueprintable)
class ECLIPSECITY_API AECPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AECPlayerCharacter(const FObjectInitializer& ObjectInitializer);

	// ---- AActor / APawn interface ----
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	// --------------------------------

	/** Spring-arm camera rig (created in C++ so camera code has a stable ref). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Eclipse City|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Eclipse City|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Eclipse City|Interaction")
	TObjectPtr<UECInteractionComponent> InteractionComponent;

	// ---- Input-driven movement API (called by PlayerController) ----
	void ProcessMoveInput(const FVector2D& MovementVector);
	void ProcessLookInput(const FVector2D& LookVector);
	void SetSprinting(bool bSprinting);
	void AttemptInteraction();
	void TryEnterNearbyVehicle();
	void CycleCameraMode();

	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Camera")
	int32 GetCameraMode() const { return CameraMode; }

protected:
	enum class EECInteractionScan : uint8 { None, Overlap };

	// Camera modes: 0 = close follow, 1 = far follow, 2 = cinematic shoulder.
	int32 CameraMode = 0;

	UPROPERTY(EditDefaultsOnly, Category = "Eclipse City|Movement")
	float WalkSpeed = 220.f;

	UPROPERTY(EditDefaultsOnly, Category = "Eclipse City|Movement")
	float SprintSpeed = 480.f;

	bool bIsSprinting = false;

	/** Radius used when scanning for an enterable vehicle near the player. */
	UPROPERTY(EditDefaultsOnly, Category = "Eclipse City|Vehicle")
	float VehicleEntryRange = 350.f;
};
