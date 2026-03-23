// Fill out your copyright notice in the Description page of Project Settings.


#include "SwordInteractableActor.h"


void ASwordInteractableActor::Interact_Implementation(AActor* Interactor)
{
	Super::Interact_Implementation(Interactor);

	_currentNumber++;

	if (_currentNumber >= 10)
		_currentNumber = 0;
	
	int pitch = _currentNumber * 36;

	SetActorRelativeRotation(FRotator(pitch, 42, 0));
	//SetActorRelativeRotation(FRotator(180, 90, 0));
	
}
