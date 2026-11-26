// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "ECNPCController.generated.h"

class UStateTree;
class AECNPCCharacter;

/**
 * AI controller for important NPCs (Group A, §9).
 *
 * Drives behavior through a StateTree (commuting / working / shopping / socializing
 * / reacting to events, §9.6) and senses the world via AI Perception (§9.8).
 * Schedules, perception and StateTree are data-driven; this class wires them up.
 */
UCLASS()
class ECLIPSECITY_API AECNPCController : public AAIController
{
	GENERATED_BODY()

public:
	AECNPCController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaSeconds) override;

	/** StateTree asset authored in-editor (§9.6). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eclipse City|AI")
	TSoftObjectPtr<UStateTree> StateTreeAsset;

	/** AI Perception component (sight/hearing), configured in-editor or below. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Eclipse City|AI")
	TObjectPtr<UAIPerceptionComponent> PerceptionComponent;

	/** Called by perception when a stimulus is registered (§9.8). */
	UFUNCTION()
	void OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors);

protected:
	UPROPERTY()
	TObjectPtr<AECNPCCharacter> ControlledNPC = nullptr;

	/** Whether we successfully started the StateTree logic. */
	bool bStateTreeStarted = false;
};
