// Copyright Eclipse City Project. All Rights Reserved.

#include "Core/ECPlayerController.h"

#include "Core/ECPlayerCharacter.h"
#include "Player/ECInputConfig.h"
#include "EclipseCity.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

AECPlayerController::AECPlayerController()
{
	bAutoManageActiveCameraTarget = true;
	bFindCameraComponentWhenViewTarget = true;
}

void AECPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// Add the default input mapping context (once) for this local player. We keep
	// it active across vehicle possession so the vehicle can bind its own driving
	// actions from the same IMC (§16.2). It is removed only when the controller
	// itself goes away.
	if (UEnhancedInputLocalPlayerSubsystem* Subsys = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (UECInputConfig* Cfg = GetInputConfig())
		{
			if (Cfg->DefaultMappingContext && !Subsys->HasMappingContext(Cfg->DefaultMappingContext))
			{
				Subsys->AddMappingContext(Cfg->DefaultMappingContext, 0);
			}
		}
	}
}

void AECPlayerController::OnUnPossess()
{
	// Intentionally do NOT remove the mapping context here (see OnPossess):
	// possession simply transfers to the vehicle pawn, which binds the driving
	// actions from the same IMC.
	Super::OnUnPossess();
}

void AECPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		UECInputConfig* Cfg = GetInputConfig();
		if (!Cfg)
		{
			UE_LOG(LogECPlayer, Warning, TEXT("No InputConfigAsset set on PlayerController."));
			return;
		}

		// Bind each action to its handler. Missing assets are skipped safely.
		if (Cfg->MoveAction)          EIC->BindAction(Cfg->MoveAction, ETriggerEvent::Triggered, this, &AECPlayerController::HandleMove);
		if (Cfg->LookAction)          EIC->BindAction(Cfg->LookAction, ETriggerEvent::Triggered, this, &AECPlayerController::HandleLook);
		if (Cfg->SprintAction)        EIC->BindAction(Cfg->SprintAction, ETriggerEvent::Triggered, this, &AECPlayerController::HandleSprint);
		if (Cfg->JumpAction)          EIC->BindAction(Cfg->JumpAction, ETriggerEvent::Started, this, &AECPlayerController::HandleJump);
		if (Cfg->InteractAction)      EIC->BindAction(Cfg->InteractAction, ETriggerEvent::Started, this, &AECPlayerController::HandleInteract);
		if (Cfg->EnterVehicleAction)  EIC->BindAction(Cfg->EnterVehicleAction, ETriggerEvent::Started, this, &AECPlayerController::HandleEnterVehicle);
		if (Cfg->ExitVehicleAction)   EIC->BindAction(Cfg->ExitVehicleAction, ETriggerEvent::Started, this, &AECPlayerController::HandleExitVehicle);
		if (Cfg->PauseAction)         EIC->BindAction(Cfg->PauseAction, ETriggerEvent::Started, this, &AECPlayerController::HandlePause);
		if (Cfg->MapAction)           EIC->BindAction(Cfg->MapAction, ETriggerEvent::Started, this, &AECPlayerController::HandleMap);
		if (Cfg->CameraModeAction)    EIC->BindAction(Cfg->CameraModeAction, ETriggerEvent::Started, this, &AECPlayerController::HandleCameraMode);
	}
}

UECInputConfig* AECPlayerController::GetInputConfig()
{
	if (CachedInputConfig)
	{
		return CachedInputConfig;
	}
	if (InputConfigAsset.IsNull())
	{
		return nullptr;
	}
	CachedInputConfig = InputConfigAsset.LoadSynchronous();
	return CachedInputConfig;
}

void AECPlayerController::HandleMove(const FInputActionValue& Value)
{
	if (AECPlayerCharacter* Pawn = Cast<AECPlayerCharacter>(GetPawn()))
	{
		Pawn->ProcessMoveInput(Value.Get<FVector2D>());
	}
}

void AECPlayerController::HandleLook(const FInputActionValue& Value)
{
	if (AECPlayerCharacter* Pawn = Cast<AECPlayerCharacter>(GetPawn()))
	{
		Pawn->ProcessLookInput(Value.Get<FVector2D>());
	}
}

void AECPlayerController::HandleSprint(const FInputActionValue& Value)
{
	if (AECPlayerCharacter* Pawn = Cast<AECPlayerCharacter>(GetPawn()))
	{
		Pawn->SetSprinting(Value.Get<bool>());
	}
}

void AECPlayerController::HandleJump(const FInputActionValue& Value)
{
	if (AECPlayerCharacter* Pawn = Cast<AECPlayerCharacter>(GetPawn()))
	{
		Pawn->Jump();
	}
}

void AECPlayerController::HandleInteract(const FInputActionValue& Value)
{
	if (AECPlayerCharacter* Pawn = Cast<AECPlayerCharacter>(GetPawn()))
	{
		Pawn->AttemptInteraction();
	}
}

void AECPlayerController::HandleEnterVehicle(const FInputActionValue& Value)
{
	if (AECPlayerCharacter* Pawn = Cast<AECPlayerCharacter>(GetPawn()))
	{
		Pawn->TryEnterNearbyVehicle();
	}
}

void AECPlayerController::HandleExitVehicle(const FInputActionValue& Value)
{
	// When possessing a vehicle, the vehicle controller handles exit; this is a
	// no-op for the character but kept for symmetry / mapping completeness.
}

void AECPlayerController::HandlePause(const FInputActionValue& Value)
{
	TogglePauseMenu();
}

void AECPlayerController::HandleMap(const FInputActionValue& Value)
{
	ToggleMap();
}

void AECPlayerController::HandleCameraMode(const FInputActionValue& Value)
{
	if (AECPlayerCharacter* Pawn = Cast<AECPlayerCharacter>(GetPawn()))
	{
		Pawn->CycleCameraMode();
	}
}

void AECPlayerController::TogglePauseMenu()
{
	bIsPaused = !bIsPaused;
	// The actual UMG widget is composed in Blueprint/UMG (BLOCKED asset). This
	// call is the code hook; the widget layer reacts to bIsPaused via a delegate.
	UE_LOG(LogECPlayer, Log, TEXT("Pause menu toggled: %s"), bIsPaused ? TEXT("OPEN") : TEXT("CLOSED"));
}

void AECPlayerController::ToggleMap()
{
	bIsMapOpen = !bIsMapOpen;
	UE_LOG(LogECPlayer, Log, TEXT("Map toggled: %s"), bIsMapOpen ? TEXT("OPEN") : TEXT("CLOSED"));
}
