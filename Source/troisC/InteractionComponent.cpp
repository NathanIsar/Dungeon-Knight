// Fill out your copyright notice in the Description page of Project Settings.

#include "InteractionComponent.h"
#include "InteractableInterface.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "DrawDebugHelpers.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	// Create interaction sphere
	InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
	InteractionSphere->SetSphereRadius(InteractionRange);
	InteractionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	InteractionSphere->SetGenerateOverlapEvents(true);
}

void UInteractionComponent::BeginPlay()
{
	Super::BeginPlay();

	// Setup sphere component
	if (InteractionSphere)
	{
		InteractionSphere->SetupAttachment(GetOwner()->GetRootComponent());
		InteractionSphere->SetSphereRadius(InteractionRange);
		
		// Bind overlap events
		InteractionSphere->OnComponentBeginOverlap.AddDynamic(this, &UInteractionComponent::OnOverlapBegin);
		InteractionSphere->OnComponentEndOverlap.AddDynamic(this, &UInteractionComponent::OnOverlapEnd);
	}
}

void UInteractionComponent::TryInteract()
{
	// Check cooldown
	if (!bCanInteract)
	{
		if (bDebugMode)
			UE_LOG(LogTemp, Warning, TEXT("Interaction on cooldown"));
		return;
	}

	// Check if we have a valid target
	if (!CurrentInteractable)
	{
		// Try to find one with line trace
		AActor* Owner = GetOwner();
		if (!Owner) return;

		FVector Start = Owner->GetActorLocation();
		FVector End = Start + Owner->GetActorForwardVector() * InteractionRange;

		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(Owner);

		if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
		{
			if (Hit.GetActor() && Hit.GetActor()->Implements<UInteractableInterface>())
			{
				CurrentInteractable = Hit.GetActor();
			}
		}

		if (!CurrentInteractable)
		{
			if (bDebugMode)
				UE_LOG(LogTemp, Warning, TEXT("No interactable found"));
			return;
		}
	}

	// Check if can interact
	if (!IInteractableInterface::Execute_CanInteract(CurrentInteractable))
	{
		if (bDebugMode)
			UE_LOG(LogTemp, Warning, TEXT("Cannot interact with %s"), *CurrentInteractable->GetName());
		return;
	}

	// Execute interaction
	IInteractableInterface::Execute_Interact(CurrentInteractable, GetOwner());

	FString InteractedActorName = CurrentInteractable->GetName();

	// Recalculate best interactable after interaction
	AActor* NewBest = FindBestInteractable();
	if (NewBest != CurrentInteractable)
	{
		UpdateCurrentInteractable(NewBest);
	}

	// Start cooldown
	bCanInteract = false;
	GetWorld()->GetTimerManager().SetTimer(
		CooldownTimerHandle,
		this,
		&UInteractionComponent::ResetCooldown,
		GlobalCooldown,
		false
	);

	if (bDebugMode)
		UE_LOG(LogTemp, Log, TEXT("Interacted with %s"), *InteractedActorName);
}

void UInteractionComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Check if actor implements interface
	if (OtherActor && OtherActor != GetOwner() && OtherActor->Implements<UInteractableInterface>())
	{
		// Notify the interactable
		IInteractableInterface::Execute_OnInteractionRangeEntered(OtherActor, GetOwner());

		// Update current target if we don't have one
		if (!CurrentInteractable)
		{
			UpdateCurrentInteractable(OtherActor);
		}
		else
		{
			// Or if this one is better 
			AActor* BestInteractable = FindBestInteractable();
			if (BestInteractable != CurrentInteractable)
			{
				UpdateCurrentInteractable(BestInteractable);
			}
		}

		if (bDebugMode)
			UE_LOG(LogTemp, Log, TEXT("Interactable entered range: %s"), *OtherActor->GetName());
	}
}

void UInteractionComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor->Implements<UInteractableInterface>())
	{
		// Notify the interactable
		IInteractableInterface::Execute_OnInteractionRangeExited(OtherActor, GetOwner());

		// If this was our current target, find a new one
		if (OtherActor == CurrentInteractable)
		{
			AActor* NewBest = FindBestInteractable();
			UpdateCurrentInteractable(NewBest);
		}

		if (bDebugMode)
			UE_LOG(LogTemp, Log, TEXT("Interactable left range: %s"), *OtherActor->GetName());
	}
}

AActor* UInteractionComponent::FindBestInteractable()
{
	if (!InteractionSphere) return nullptr;

	AActor* Owner = GetOwner();
	if (!Owner) return nullptr;

	TArray<AActor*> OverlappingActors;
	InteractionSphere->GetOverlappingActors(OverlappingActors);

	AActor* BestActor = nullptr;
	float BestScore = -1.f;

	FVector OwnerLocation = Owner->GetActorLocation();
	FVector OwnerForward = Owner->GetActorForwardVector();

	for (AActor* Actor : OverlappingActors)
	{
		if (!Actor || Actor == Owner || !Actor->Implements<UInteractableInterface>())
			continue;

		if (!IInteractableInterface::Execute_CanInteract(Actor))
			continue;

		// Calculate score based on distance and angle
		FVector ToActor = (Actor->GetActorLocation() - OwnerLocation).GetSafeNormal();
		float Distance = FVector::Dist(OwnerLocation, Actor->GetActorLocation());
		float DotProduct = FVector::DotProduct(OwnerForward, ToActor);

		// Score: favor actors in front and closer
		float Score = DotProduct * (1.f - (Distance / InteractionRange));

		if (Score > BestScore)
		{
			BestScore = Score;
			BestActor = Actor;
		}
	}

	return BestActor;
}

void UInteractionComponent::ResetCooldown()
{
	bCanInteract = true;
}

void UInteractionComponent::UpdateCurrentInteractable(AActor* NewInteractable)
{
	if (CurrentInteractable != NewInteractable)
	{
		// Clear old target
		if (CurrentInteractable)
		{
			OnInteractableLost.Broadcast();
		}

		// Set new target
		CurrentInteractable = NewInteractable;

		// Notify UI
		if (CurrentInteractable)
		{
			OnInteractableDetected.Broadcast(CurrentInteractable);
		}
	}
}