// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Baseinteractableactor.h"
#include "SwordInteractableActor.generated.h"

/**
 * 
 */
UCLASS()
class TROISC_API ASwordInteractableActor : public ABaseInteractableActor
{
	GENERATED_BODY()
	
	int _currentNumber;

	virtual void Interact_Implementation(AActor* Interactor) override;

public:
	
	int GetNumber() const { return _currentNumber; }
	
	
	
};
