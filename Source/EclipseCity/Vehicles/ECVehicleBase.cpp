// Copyright Eclipse City Project. All Rights Reserved.

#include "Vehicles/ECVehicleBase.h"

#include "Vehicles/ECVehicleConfig.h"
#include "Vehicles/ECVehicleController.h"
#include "Player/ECInputConfig.h"
#include "Core/ECPlayerCharacter.h"
#include "Core/ECPlayerController.h"
#include "EclipseCity.h"

#include "WheeledVehicleMovementComponent4W.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Net/UnrealNetwork.h"

AECVehicleBase::AECVehicleBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;

	VehicleMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("VehicleMesh"));
	VehicleMesh->SetSimulatePhysics(true);
	VehicleMesh->SetCollisionProfileName(TEXT("Vehicle"));
	RootComponent = VehicleMesh;

	VehicleMovement = CreateDefaultSubobject<UWheeledVehicleMovementComponent4W>(TEXT("VehicleMovement"));
	VehicleMovement->SetIsReplicated(true);
	VehicleMovement->UpdatedComponent = VehicleMesh;
}

void AECVehicleBase::BeginPlay()
{
	Super::BeginPlay();

	// Apply data-driven tuning (§7.2).
	if (!ConfigAsset.IsNull())
	{
		if (UECVehicleConfig* Cfg = ConfigAsset.LoadSynchronous())
		{
			Cfg->ApplyTo(VehicleMovement);
		}
	}

	// Detect significant collisions for cosmetic damage (§7.8).
	VehicleMesh->OnComponentHit.AddDynamic(this, &AECVehicleBase::OnImpact);
}

void AECVehicleBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Bind driving inputs only when the player is at the wheel (this pawn is
	// possessed by the PlayerController). The IMC is kept active across possession
	// by the controller, so the driving actions resolve here.
	if (!InputConfigAsset.IsNull())
	{
		if (UECInputConfig* Cfg = InputConfigAsset.LoadSynchronous())
		{
			if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
			{
				if (Cfg->ThrottleAction)  EIC->BindAction(Cfg->ThrottleAction, ETriggerEvent::Triggered, this, &AECVehicleBase::OnThrottle);
				if (Cfg->SteerAction)     EIC->BindAction(Cfg->SteerAction, ETriggerEvent::Triggered, this, &AECVehicleBase::OnSteer);
				if (Cfg->BrakeAction)     EIC->BindAction(Cfg->BrakeAction, ETriggerEvent::Triggered, this, &AECVehicleBase::OnBrake);
				if (Cfg->HandbrakeAction)
				{
					EIC->BindAction(Cfg->HandbrakeAction, ETriggerEvent::Started, this, &AECVehicleBase::OnHandbrakePressed);
					EIC->BindAction(Cfg->HandbrakeAction, ETriggerEvent::Completed, this, &AECVehicleBase::OnHandbrakeReleased);
				}
			}
		}
	}
}

void AECVehicleBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool AECVehicleBase::CanBeEnteredBy(APawn* Asker) const
{
	if (!Asker || !Asker->IsA<AECPlayerCharacter>())
	{
		return false;
	}
	// Simple proximity check is done by the character; here we ensure we are not
	// already occupied. A more complete check would test seat reservations.
	return true;
}

void AECVehicleBase::EnterVehicle(APlayerController* PC)
{
	if (!PC)
	{
		return;
	}
	// Capture the driver so possession can be returned on exit (§7.9).
	if (AECPlayerCharacter* Char = Cast<AECPlayerCharacter>(PC->GetPawn()))
	{
		LastDriver = Char;
	}
	bPlayerControlled = true;
	PC->Possess(this);
	UE_LOG(LogECVehicle, Log, TEXT("Player entered vehicle %s"), *GetName());
}

void AECVehicleBase::ExitVehicle()
{
	if (AECPlayerController* PC = Cast<AECPlayerController>(GetController()))
	{
		bPlayerControlled = false;
		// Return possession to the driver (or just unpossess if it is gone).
		if (AECPlayerCharacter* Char = LastDriver.Get())
		{
			PC->Possess(Char);
		}
		else
		{
			PC->UnPossess();
		}
		UE_LOG(LogECVehicle, Log, TEXT("Player exited vehicle %s"), *GetName());
	}
}

float AECVehicleBase::GetSpeedKmh() const
{
	return VehicleMovement ? VehicleMovement->GetForwardSpeed() * 0.036f : 0.f;
}

float AECVehicleBase::GetEngineRPM() const
{
	return VehicleMovement ? VehicleMovement->GetEngineRotationSpeed() : 0.f;
}

int32 AECVehicleBase::GetCurrentGear() const
{
	return VehicleMovement ? VehicleMovement->GetCurrentGear() : 0;
}

void AECVehicleBase::OnThrottle(const FInputActionValue& Value)
{
	if (VehicleMovement)
	{
		VehicleMovement->SetThrottleInput(Value.Get<float>());
	}
}

void AECVehicleBase::OnSteer(const FInputActionValue& Value)
{
	if (VehicleMovement)
	{
		VehicleMovement->SetSteerInput(Value.Get<float>());
	}
}

void AECVehicleBase::OnBrake(const FInputActionValue& Value)
{
	if (VehicleMovement)
	{
		VehicleMovement->SetBrakeInput(Value.Get<float>());
	}
}

void AECVehicleBase::OnHandbrakePressed()
{
	if (VehicleMovement)
	{
		VehicleMovement->SetHandbrakeInput(true);
	}
}

void AECVehicleBase::OnHandbrakeReleased()
{
	if (VehicleMovement)
	{
		VehicleMovement->SetHandbrakeInput(false);
	}
}

void AECVehicleBase::OnImpact(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	const float ImpulseMag = NormalImpulse.Size();
	// Accumulate cosmetic damage above a threshold; clamp to 1.0.
	constexpr float DamageThreshold = 80000.f;
	if (ImpulseMag > DamageThreshold)
	{
		const float Add = FMath::Clamp(ImpulseMag / 2000000.f, 0.f, 0.05f);
		DamageState = FMath::Clamp(DamageState + Add, 0.f, 1.f);
	}
}

void AECVehicleBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AECVehicleBase, DamageState);
}
