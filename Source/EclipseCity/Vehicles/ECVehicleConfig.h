// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Curves/RichCurve.h"
#include "GameplayTagContainer.h"
#include "ECVehicleConfig.generated.h"

class UWheeledVehicleMovementComponent4W;
class AWheeledVehicleWheel;
class USoundBase;

/**
 * Data-driven Chaos vehicle tuning (§7.2, §7.3).
 *
 * One instance per vehicle archetype (Sedan, Sport Sedan, Hatchback, SUV, Van...).
 * The actual physics is Chaos (UWheeledVehicleMovementComponent4W); this asset is
 * the single source of truth for that vehicle's feel and is applied at BeginPlay
 * via ApplyTo(). Per-wheel suspension/friction live on the wheel Blueprint class
 * (authored in-editor) referenced by WheelSetups.
 */
UCLASS(BlueprintType)
class ECLIPSECITY_API UECVehicleConfig : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Vehicle class tag, e.g. EC.Vehicle.Class.Sedan (used for spawn/UI filters). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Identity")
	FGameplayTag VehicleClassTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Identity")
	FText DisplayName;

	// ---- Mass / inertia ----
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Chassis", meta = (ClampMin = "200", ClampMax = "12000"))
	float MassKg = 1500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Chassis")
	FVector InertiaTensorScale = FVector(1.f, 1.f, 1.f);

	// ---- Engine ----
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "0"))
	float MaxEngineTorque = 600.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "1"))
	float MaxEngineRPM = 4500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "0"))
	float EngineIdleRPM = 800.f;

	/** Torque multiplier vs normalized RPM (X in [0,1]). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Engine")
	FRuntimeFloatCurve TorqueCurve;

	// ---- Transmission ----
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Transmission")
	bool bAutomaticGears = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Transmission")
	float FinalDriveRatio = 3.2f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Transmission")
	TArray<float> ForwardGearRatios = { 3.0f, 2.2f, 1.6f, 1.1f, 0.9f };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Transmission")
	TArray<float> ReverseGearRatios = { 3.5f };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Transmission")
	float ChangeUpRPM = 3800.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Transmission")
	float ChangeDownRPM = 1500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Transmission", meta = (ClampMin = "0", ClampMax = "1"))
	float TransmissionEfficiency = 0.9f;

	// ---- Steering ----
	/** Steering angle (deg) vs speed (X in cm/s). More steer at low speed. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Steering")
	FRuntimeFloatCurve SteeringCurve;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Steering", meta = (ClampMin = "0"))
	float SteerSpeed = 8.f;

	// ---- Aero / drag ----
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aero", meta = (ClampMin = "0"))
	float DragCoefficient = 0.3f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aero")
	FVector DownforceCoefficient = FVector(0.f, 0.f, 0.f);

	// ---- Wheels ----
	USTRUCT(BlueprintType)
	struct FECCarWheelSetup
	{
		GENERATED_BODY()

		/** Wheel Blueprint class (AWheeledVehicleWheel) carrying suspension/friction. */
		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wheel")
		TSubclassOf<AWheeledVehicleWheel> WheelClass;

		/** Skeletal mesh bone the wheel attaches to (must match the mesh!). */
		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wheel")
		FName BoneName;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wheel")
		FVector AdditionalOffset = FVector::ZeroVector;
	};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wheels")
	TArray<FECCarWheelSetup> WheelSetups;

	// ---- Audio ----
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Audio")
	TSoftObjectPtr<USoundBase> EngineSoundLoop;

	/** Applies this config onto a Chaos 4W movement component. */
	void ApplyTo(UWheeledVehicleMovementComponent4W* Movement) const;

#if WITH_EDITORONLY_DATA
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("ECVehicleConfig", GetFName());
	}
#endif
};
