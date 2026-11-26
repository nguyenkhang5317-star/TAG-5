// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ECVehicleBase.generated.h"

class UWheeledVehicleMovementComponent4W;
class USkeletalMeshComponent;
class UECVehicleConfig;
class UECInputConfig;
class APlayerController;
class AECPlayerCharacter;
class AECVehicleController;

/**
 * Base Chaos vehicle pawn (§7.4 - §7.9).
 *
 * Real physics via UWheeledVehicleMovementComponent4W, configured from an
 * EC_VehicleConfig data asset. Supports player possession (EnterVehicle) and AI
 * possession (traffic / NPC driving). Collision, weight transfer, suspension and
 * steering all come from the Chaos simulation — no transform teleportation (§23-7).
 */
UCLASS(Blueprintable)
class ECLIPSECITY_API AECVehicleBase : public APawn
{
	GENERATED_BODY()

public:
	AECVehicleBase(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaSeconds) override;

	/** Vehicle skeleton + Chaos physics. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Eclipse City|Vehicle")
	TObjectPtr<USkeletalMeshComponent> VehicleMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Eclipse City|Vehicle")
	TObjectPtr<UWheeledVehicleMovementComponent4W> VehicleMovement;

	/** Tuning data asset applied at BeginPlay. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|Vehicle")
	TSoftObjectPtr<UECVehicleConfig> ConfigAsset;

	/** Input config (same asset the player controller uses) for driving bindings. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|Vehicle")
	TSoftObjectPtr<UECInputConfig> InputConfigAsset;

	// ---- Entry / exit (§7.9) ----
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Vehicle")
	bool CanBeEnteredBy(APawn* Asker) const;

	/** Hands possession of this vehicle to the player controller. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Vehicle")
	void EnterVehicle(APlayerController* PC);

	/** Returns possession to a nearby character (or spawns one) and unpossesses. */
	UFUNCTION(BlueprintCallable, Category = "Eclipse City|Vehicle")
	void ExitVehicle();

	/** Current speed in km/h (for HUD / audio). */
	UFUNCTION(BlueprintPure, Category = "Eclipse City|Vehicle")
	float GetSpeedKmh() const;

	UFUNCTION(BlueprintPure, Category = "Eclipse City|Vehicle")
	float GetEngineRPM() const;

	UFUNCTION(BlueprintPure, Category = "Eclipse City|Vehicle")
	int32 GetCurrentGear() const;

	/** 0..1 normalized cosmetic damage; real deformation is Geometry Collection (§8.3). */
	UFUNCTION(BlueprintPure, Category = "Eclipse City|Vehicle")
	float GetDamageState() const { return DamageState; }

protected:
	// Player driving input handlers (bound when possessed by a PlayerController).
	void OnThrottle(const FInputActionValue& Value);
	void OnSteer(const FInputActionValue& Value);
	void OnBrake(const FInputActionValue& Value);
	void OnHandbrakePressed();
	void OnHandbrakeReleased();

	// Cosmetic damage accumulation from impact events (§7.8).
	UFUNCTION()
	void OnImpact(UPrimitiveComponent* HitComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UPROPERTY(Replicated)
	float DamageState = 0.f;

	/** Whether the current controller is the player (vs AI traffic). */
	bool bPlayerControlled = false;

	/** The character that entered, so possession can be returned on exit (§7.9). */
	UPROPERTY()
	TWeakObjectPtr<AECPlayerCharacter> LastDriver;
};
