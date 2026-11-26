// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ECInteractionComponent.generated.h"

class APawn;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractionTargetChanged, AActor*, NewTarget);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractionExecuted, AActor*, Target);

/**
 * Attached to the player (and optionally NPCs). Polls for the best nearby
 * IECInteractable each tick at a throttled rate, exposes the current prompt to
 * the UI, and executes the interaction on request (§14).
 *
 * Validation (distance, visibility, availability, required conditions) is
 * delegated to the target via IECInteractable::CanInteract so the logic stays
 * data-driven per object.
 */
UCLASS(ClassGroup = (EclipseCity), meta = (BlueprintSpawnableComponent))
class ECLIPSECITY_API UECInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UECInteractionComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Called by the controller when the Interact input fires. */
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void ExecuteInteraction();

	/** Current best interactable, or nullptr. Validated each update. */
	UFUNCTION(BlueprintPure, Category = "Interaction")
	AActor* GetCurrentTarget() const { return CurrentTarget; }

	UFUNCTION(BlueprintPure, Category = "Interaction")
	FText GetCurrentPrompt() const { return CurrentPrompt; }

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractionTargetChanged OnInteractionTargetChanged;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractionExecuted OnInteractionExecuted;

	/** Max interaction distance (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	float InteractionRange = 220.f;

	/** How often (seconds) to re-scan for targets. Keeps Tick cheap (§19.2). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	float ScanInterval = 0.1f;

protected:
	void ScanForTarget();

	UPROPERTY()
	TObjectPtr<AActor> CurrentTarget = nullptr;

	FText CurrentPrompt;

	float ScanAccumulator = 0.f;
};
