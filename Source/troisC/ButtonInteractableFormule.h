// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Baseinteractableactor.h"
#include "ButtonInteractableFormule.generated.h"

class ASwordInteractableActor;

/**
 * 
 */
UCLASS()
class TROISC_API AButtonInteractableFormule : public ABaseInteractableActor
{
	GENERATED_BODY()

	virtual void Interact_Implementation(AActor* Interactor) override;
	
	

	protected:
	virtual void BeginPlay() override;

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Button")
	ASwordInteractableActor* LeftSword;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Button")
	ASwordInteractableActor* RightSword;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Button")
	AActor* PuzzleResult;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Button")
	AActor* SpawnObject;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vector")
	FVector Position;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Booleans")
	bool isActive = false;
		
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	int numberResult;
	
};
