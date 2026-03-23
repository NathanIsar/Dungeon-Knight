// Fill out your copyright notice in the Description page of Project Settings.


#include "ButtonInteractableFormule.h"

#include "SwordInteractableActor.h"
#include "ValueProvider.h"

void AButtonInteractableFormule::Interact_Implementation(AActor* Interactor)
{
	Super::Interact_Implementation(Interactor);

	numberResult = LeftSword->GetNumber() * 10 + RightSword->GetNumber();
	
	if (PuzzleResult && PuzzleResult->Implements<UValueProvider>())
	{
		int32 result = IValueProvider::Execute_GetValue(PuzzleResult);
		
		if (numberResult == result)
			isActive = true;
	}
	
	
	if (isActive)
	{
		// TODO end
		SpawnObject->SetActorLocation(Position);
		SpawnObject->SetActorRotation(FRotator(90, 40, 100));
		SetActorRelativeRotation(FRotator(numberResult * 40, 80, 10));
	}
		
	
}

void AButtonInteractableFormule::BeginPlay()
{
	Super::BeginPlay();
}

