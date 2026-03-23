// Fill out your copyright notice in the Description page of Project Settings.


#include "DoorActor.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ADoorActor::ADoorActor()
{
    // Create door frame
    DoorFrame = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorFrame"));
    DoorFrame->SetupAttachment(RootComponent);

    // Create door mesh
    DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
    DoorMesh->SetupAttachment(DoorFrame);

    // Set interaction prompt
    InteractionFeedback.InteractionPrompt = FText::FromString("Press E to Open");
}

void ADoorActor::BeginPlay()
{
    Super::BeginPlay();

    // Store initial rotation
    ClosedRotation = DoorMesh->GetRelativeRotation();
    OpenRotation = ClosedRotation + FRotator(0.f, OpenAngle, 0.f);

    // Set initial state
    if (bRequiresKey)
    {
        SetInteractionState(EInteractionState::Locked);
        InteractionFeedback.InteractionPrompt = FText::FromString("Locked - Requires Key");
    }
}

void ADoorActor::Interact_Implementation(AActor* Interactor)
{
    if (!CanInteract_Implementation())
    {
        UE_LOG(LogTemp, Warning, TEXT("Cannot interact with door in current state"));
        return;
    }

    // Check if door is locked and requires key
    if (bRequiresKey && CurrentState == EInteractionState::Locked)
    {
        if (CheckHasKey(Interactor))
        {
            // Unlock door
            SetInteractionState(EInteractionState::Idle);
            InteractionFeedback.InteractionPrompt = FText::FromString("Press E to Open");
            PlayInteractionFeedback();
            UE_LOG(LogTemp, Log, TEXT("Door unlocked!"));
        }
        else
        {
            // Play locked sound
            OnDoorLocked();
            UE_LOG(LogTemp, Warning, TEXT("Door is locked! Need key: %s"), *RequiredKeyID.ToString());
        }
        return;
    }

    // Toggle door
    if (DoorState == EDoorState::Open)
    {
        CloseDoor();
    }

    // Call base implementation for feedback
    Super::Interact_Implementation(Interactor);
}

bool ADoorActor::CanInteract_Implementation() const
{
    // Si la porte est verrouillée, on peut tenter d'interagir
    if (bRequiresKey && CurrentState == EInteractionState::Locked)
    {
        return true;
    }
    
    if (DoorState == EDoorState::Closed)
    {
        return false;
    }
    
    return Super::CanInteract_Implementation() && DoorState == EDoorState::Open;
}

void ADoorActor::UnlockAndOpen()
{
    UE_LOG(LogTemp, Warning, TEXT("=== UnlockAndOpen START ==="));
    UE_LOG(LogTemp, Log, TEXT("Current DoorState: %d"), static_cast<int32>(DoorState));
    
    if (DoorState == EDoorState::Open || DoorState == EDoorState::Opening)
    {
        UE_LOG(LogTemp, Warning, TEXT("Door is already open or opening!"));
        return;
    }
    
    GetWorld()->GetTimerManager().ClearTimer(LerpTimerHandle);
    GetWorld()->GetTimerManager().ClearTimer(AnimationTimerHandle);
    GetWorld()->GetTimerManager().ClearTimer(AutoCloseTimerHandle);
    
    if (CurrentState == EInteractionState::Locked)
    {
        UE_LOG(LogTemp, Log, TEXT("Unlocking door..."));
        SetInteractionState(EInteractionState::Idle);
    }
    
    DoorState = EDoorState::Closed;
    DoorMesh->SetRelativeRotation(ClosedRotation);
    
    UE_LOG(LogTemp, Log, TEXT("Opening door..."));
    
    OpenDoor();
    
    UE_LOG(LogTemp, Warning, TEXT("=== UnlockAndOpen END ==="));
}

void ADoorActor::OpenDoor()
{
    DoorState = EDoorState::Opening;
    InteractionFeedback.InteractionPrompt = FText::FromString("Opening...");
    
    if (OpenSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, OpenSound, GetActorLocation());
        UE_LOG(LogTemp, Log, TEXT("Playing open sound"));
    }
    
    LerpAlpha = 0.f;
    StartRotation = DoorMesh->GetRelativeRotation();
    TargetRotation = OpenRotation;
    
    GetWorld()->GetTimerManager().SetTimer(
        LerpTimerHandle,
        this,
        &ADoorActor::UpdateOpenAnimation,
        0.016f,  // ~60 FPS
        true     // Loop
    );

    UE_LOG(LogTemp, Log, TEXT("Door opening animation started..."));
}

void ADoorActor::CloseDoor()
{
    DoorState = EDoorState::Closing;
    InteractionFeedback.InteractionPrompt = FText::FromString("Closing...");
    
    GetWorld()->GetTimerManager().ClearTimer(AutoCloseTimerHandle);
    
    if (CloseSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, CloseSound, GetActorLocation());
        UE_LOG(LogTemp, Log, TEXT("Playing close sound"));
    }
    
    LerpAlpha = 0.f;
    StartRotation = DoorMesh->GetRelativeRotation();
    TargetRotation = ClosedRotation;
    
    GetWorld()->GetTimerManager().SetTimer(
        LerpTimerHandle,
        this,
        &ADoorActor::UpdateCloseAnimation,
        0.016f,  // ~60 FPS
        true     // Loop
    );

    UE_LOG(LogTemp, Log, TEXT("Door closing animation started..."));
}

void ADoorActor::UpdateOpenAnimation()
{
    // Incrémenter l'alpha (0 à 1 sur 2 secondes)
    LerpAlpha += GetWorld()->GetDeltaSeconds() / OpenDuration;
    
    if (LerpAlpha >= 1.f)
    {
        // Animation terminée
        LerpAlpha = 1.f;
        GetWorld()->GetTimerManager().ClearTimer(LerpTimerHandle);
        
        // Forcer la rotation finale
        DoorMesh->SetRelativeRotation(TargetRotation);
        
        // Changer l'état
        DoorState = EDoorState::Open;
        InteractionFeedback.InteractionPrompt = FText::FromString("Press E to Close");
        OnDoorOpened();
        
        // Auto-close si activé
        if (bAutoClose)
        {
            ScheduleAutoClose();
        }
        
        UE_LOG(LogTemp, Log, TEXT("Door fully opened!"));
    }
    else
    {
        // Interpolation smooth (ease in-out)
        float SmoothAlpha = FMath::SmoothStep(0.f, 1.f, LerpAlpha);
        FRotator NewRotation = FMath::Lerp(StartRotation, TargetRotation, SmoothAlpha);
        DoorMesh->SetRelativeRotation(NewRotation);
    }
}

void ADoorActor::UpdateCloseAnimation()
{
    // Incrémenter l'alpha (0 à 1 sur 2 secondes)
    LerpAlpha += GetWorld()->GetDeltaSeconds() / OpenDuration;
    
    if (LerpAlpha >= 1.f)
    {
        // Animation terminée
        LerpAlpha = 1.f;
        GetWorld()->GetTimerManager().ClearTimer(LerpTimerHandle);
        
        // Forcer la rotation finale
        DoorMesh->SetRelativeRotation(TargetRotation);
        
        // Changer l'état
        DoorState = EDoorState::Closed;
        InteractionFeedback.InteractionPrompt = FText::FromString("Press E to Open");
        OnDoorClosed();
        
        UE_LOG(LogTemp, Log, TEXT("Door fully closed!"));
    }
    else
    {
        // Interpolation smooth (ease in-out)
        float SmoothAlpha = FMath::SmoothStep(0.f, 1.f, LerpAlpha);
        FRotator NewRotation = FMath::Lerp(StartRotation, TargetRotation, SmoothAlpha);
        DoorMesh->SetRelativeRotation(NewRotation);
    }
}

void ADoorActor::ScheduleAutoClose()
{
    GetWorld()->GetTimerManager().SetTimer(
        AutoCloseTimerHandle,
        this,
        &ADoorActor::CloseDoor,
        AutoCloseDelay,
        false
    );
}

bool ADoorActor::CheckHasKey(AActor* Interactor)
{
    // TODO: Implement inventory check
    return false;
}






