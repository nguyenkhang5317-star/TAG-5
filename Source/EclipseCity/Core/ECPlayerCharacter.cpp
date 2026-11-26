// Copyright Eclipse City Project. All Rights Reserved.

#include "Core/ECPlayerCharacter.h"

#include "Interaction/ECInteractionComponent.h"
#include "Vehicles/ECVehicleBase.h"
#include "EclipseCity.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"

AECPlayerCharacter::AECPlayerCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;

	// Camera rig.
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SocketOffset = FVector(0.f, 0.f, 60.f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Interaction subsystem.
	InteractionComponent = CreateDefaultSubobject<UECInteractionComponent>(TEXT("InteractionComponent"));

	// Movement defaults (overridden by Blueprint subclass for the authored mesh).
	GetCharacterMovement()->NavAgentProps.bCanCrouch = true;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
}

void AECPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	}
}

void AECPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Enhanced Input binding is performed by AECPlayerController; this override is
	// intentionally a no-op so the controller remains the single input owner (§16.2).
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AECPlayerCharacter::ProcessMoveInput(const FVector2D& MovementVector)
{
	if (Controller == nullptr)
	{
		return;
	}
	const FRotator YawRot(0.f, Controller->GetControlRotation().Yaw, 0.f);
	const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
	AddMovementInput(Forward, MovementVector.Y);
	AddMovementInput(Right, MovementVector.X);
}

void AECPlayerCharacter::ProcessLookInput(const FVector2D& LookVector)
{
	if (Controller == nullptr)
	{
		return;
	}
	AddControllerYawInput(LookVector.X);
	AddControllerPitchInput(LookVector.Y);
}

void AECPlayerCharacter::SetSprinting(bool bSprinting)
{
	bIsSprinting = bSprinting;
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;
	}
}

void AECPlayerCharacter::AttemptInteraction()
{
	if (InteractionComponent)
	{
		InteractionComponent->ExecuteInteraction();
	}
}

void AECPlayerCharacter::TryEnterNearbyVehicle()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(ECCarEntry), false, this);
	if (World->OverlapMultiByChannel(
		Overlaps,
		GetActorLocation(),
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(VehicleEntryRange),
		Params))
	{
		for (const FOverlapResult& O : Overlaps)
		{
			if (AECVehicleBase* Vehicle = Cast<AECVehicleBase>(O.GetActor()))
			{
				if (Vehicle->CanBeEnteredBy(this))
				{
					Vehicle->EnterVehicle(Cast<APlayerController>(GetController()));
					return;
				}
			}
		}
	}
}

void AECPlayerCharacter::CycleCameraMode()
{
	CameraMode = (CameraMode + 1) % 3;
	switch (CameraMode)
	{
	case 0: CameraBoom->TargetArmLength = 350.f; break;
	case 1: CameraBoom->TargetArmLength = 550.f; break;
	case 2: CameraBoom->TargetArmLength = 250.f; CameraBoom->SocketOffset = FVector(60.f, 40.f, 70.f); break;
	}
	UE_LOG(LogECPlayer, Verbose, TEXT("Camera mode -> %d"), CameraMode);
}
