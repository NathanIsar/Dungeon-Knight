// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactableinterface.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EInteractionState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Active UMETA(DisplayName = "Active"),
	Locked UMETA(DisplayName = "Locked"),
	Cooldown UMETA(DisplayName = "Cooldown"),
	Disabled UMETA(DisplayName = "Disabled")
};

// Struct for interaction feedback data
USTRUCT(BlueprintType)
struct FInteractionFeedback
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText InteractionPrompt = FText::FromString("Press E to Interact");

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USoundBase* InteractionSound = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UParticleSystem* InteractionVFX = nullptr;
};

UINTERFACE(MinimalAPI, Blueprintable)
class UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

class TROISC_API IInteractableInterface
{
	GENERATED_BODY()

public:
	// Main interaction function
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(AActor* Interactor);

	// Check can interact
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	bool CanInteract() const;

	// Get current interaction state
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	EInteractionState GetInteractionState() const;

	// Get interaction feedback data
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	FInteractionFeedback GetInteractionFeedback() const;

	// Called when player enters interaction range
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void OnInteractionRangeEntered(AActor* Interactor);

	// Called when player exits interaction range
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void OnInteractionRangeExited(AActor* Interactor);
};
