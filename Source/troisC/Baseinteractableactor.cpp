// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseInteractableActor.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ABaseInteractableActor::ABaseInteractableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	// Create root component
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// Create mesh component for visual feedback
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	MeshComponent->SetupAttachment(RootComponent);
}

void ABaseInteractableActor::BeginPlay()
{
	Super::BeginPlay();

	// Set default interaction prompt
	if (InteractionFeedback.InteractionPrompt.IsEmpty())
	{
		InteractionFeedback.InteractionPrompt = FText::FromString("Press E to Interact");
	}
}

void ABaseInteractableActor::Interact_Implementation(AActor* Interactor)
{
	if (!CanInteract_Implementation())
		return;

	// Set cooldown state
	if (InteractionCooldown > 0.f)
	{
		SetInteractionState(EInteractionState::Cooldown);

		GetWorld()->GetTimerManager().SetTimer(
			CooldownTimerHandle,
			this,
			&ABaseInteractableActor::ResetCooldownState,
			InteractionCooldown,
			false
		);
	}

	// Play feedback
	PlayInteractionFeedback();

	// Call blueprint event
	OnInteracted(Interactor);

	UE_LOG(LogTemp, Log, TEXT("%s interacted with by %s"), *GetName(), *Interactor->GetName());
}

bool ABaseInteractableActor::CanInteract_Implementation() const
{
	return bIsEnabled &&
		CurrentState != EInteractionState::Disabled &&
		CurrentState != EInteractionState::Locked &&
		CurrentState != EInteractionState::Cooldown;
}

EInteractionState ABaseInteractableActor::GetInteractionState_Implementation() const
{
	return CurrentState;
}

FInteractionFeedback ABaseInteractableActor::GetInteractionFeedback_Implementation() const
{
	return InteractionFeedback;
}

void ABaseInteractableActor::OnInteractionRangeEntered_Implementation(AActor* Interactor)
{
	OnPlayerEnterRange(Interactor);
	UE_LOG(LogTemp, Log, TEXT("%s: Player entered range"), *GetName());
}

void ABaseInteractableActor::OnInteractionRangeExited_Implementation(AActor* Interactor)
{
	OnPlayerExitRange(Interactor);
	UE_LOG(LogTemp, Log, TEXT("%s: Player exited range"), *GetName());
}

void ABaseInteractableActor::SetInteractionState(EInteractionState NewState)
{
	if (CurrentState != NewState)
	{
		EInteractionState OldState = CurrentState;
		CurrentState = NewState;
		
		OnStateChanged(NewState);
		
		UE_LOG(LogTemp, Log, TEXT("%s: State changed from %d to %d"),
			*GetName(),
			static_cast<int32>(OldState),
			static_cast<int32>(NewState));
	}
}

void ABaseInteractableActor::PlayInteractionFeedback()
{
	// Play sound
	if (InteractionFeedback.InteractionSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			InteractionFeedback.InteractionSound,
			GetActorLocation()
		);
	}

	// Play particle effect
	if (InteractionFeedback.InteractionVFX)
	{
		UGameplayStatics::SpawnEmitterAtLocation(
			GetWorld(),
			InteractionFeedback.InteractionVFX,
			GetActorLocation()
		);
	}
}

void ABaseInteractableActor::ResetCooldownState()
{
	if (CurrentState == EInteractionState::Cooldown)
	{
		SetInteractionState(EInteractionState::Idle);
	}
}


