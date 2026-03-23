// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "BaseInteractableActor.generated.h"

/**
 * 
 */

UCLASS()
class TROISC_API ABaseInteractableActor : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	ABaseInteractableActor();

	// Interface implementation
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual bool CanInteract_Implementation() const override;
	virtual EInteractionState GetInteractionState_Implementation() const override;
	virtual FInteractionFeedback GetInteractionFeedback_Implementation() const override;
	virtual void OnInteractionRangeEntered_Implementation(AActor* Interactor) override;
	virtual void OnInteractionRangeExited_Implementation(AActor* Interactor) override;
	
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void SetInteractionState(EInteractionState NewState);

protected:
	virtual void BeginPlay() override;

	// State management
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|State")
	EInteractionState CurrentState = EInteractionState::Idle;

	// Interaction settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Settings")
	bool bIsEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Settings")
	float InteractionCooldown = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Settings")
	bool bRequiresLineOfSight = true;

	// Feedback
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Feedback")
	FInteractionFeedback InteractionFeedback;

	// Visual feedback
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Feedback")
	class UStaticMeshComponent* MeshComponent;

	// Blueprint events
	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnInteracted(AActor* Interactor);

	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnStateChanged(EInteractionState NewState);

	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnPlayerEnterRange(AActor* Player);

	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnPlayerExitRange(AActor* Player);
	
	// Play feedback
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void PlayInteractionFeedback();

private:
	// Cooldown timer
	FTimerHandle CooldownTimerHandle;

	void ResetCooldownState();
};
