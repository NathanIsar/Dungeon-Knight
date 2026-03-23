// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractionComponent.generated.h"

class IInteractableInterface;
class USphereComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractableDetected, AActor*, InteractableActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInteractableLost);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TROISC_API UInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInteractionComponent();

	// Try to interact with current target
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void TryInteract();

	// Get current interactable in range
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Interaction")
	AActor* GetCurrentInteractable() const { return CurrentInteractable; }

	// Delegates for UI
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractableDetected OnInteractableDetected;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractableLost OnInteractableLost;

protected:
	virtual void BeginPlay() override;

	// Interaction settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	float InteractionRange = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	float InteractionRadius = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	float GlobalCooldown = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	bool bDebugMode = false;

private:
	// Interaction sphere component
	UPROPERTY()
	USphereComponent* InteractionSphere;

	// Current interactable actor
	UPROPERTY()
	AActor* CurrentInteractable;

	// Cooldown timer
	FTimerHandle CooldownTimerHandle;
	bool bCanInteract = true;

	// Overlap callbacks
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	// Find best interactable in range
	AActor* FindBestInteractable();

	// Reset cooldown
	void ResetCooldown();

	// Update current target
	void UpdateCurrentInteractable(AActor* NewInteractable);
};
