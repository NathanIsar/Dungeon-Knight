// Fill out your copyright notice in the Description page of Project Settings.

#include "SequenceDoorActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "SequencePuzzleManager.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

ASequenceDoorActor::ASequenceDoorActor()
{
    PrimaryActorTick.bCanEverTick = false;

    // Create door frame
    DoorFrame = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorFrame"));
    DoorFrame->SetupAttachment(RootComponent);

    // Create door mesh
    DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
    DoorMesh->SetupAttachment(DoorFrame);

    // Create trigger box
    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    TriggerBox->SetupAttachment(RootComponent);
    TriggerBox->SetBoxExtent(FVector(100.f, 200.f, 100.f));
    TriggerBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    TriggerBox->SetGenerateOverlapEvents(true);

    // Interaction prompt
    InteractionFeedback.InteractionPrompt = FText::FromString("Enter the room");
}

void ASequenceDoorActor::BeginPlay()
{
    Super::BeginPlay();

    // Store rotations
    ClosedRotation = DoorMesh->GetRelativeRotation();
    OpenRotation = ClosedRotation + FRotator(0.f, OpenAngle, 0.f);

    // Start open or closed
    if (bStartOpen)
    {
        DoorMesh->SetRelativeRotation(OpenRotation);
        bIsOpen = true;
    }
    else
    {
        DoorMesh->SetRelativeRotation(ClosedRotation);
        bIsOpen = false;
    }

    // Bind trigger overlap
    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ASequenceDoorActor::OnTriggerBeginOverlap);

    UE_LOG(LogTemp, Log, TEXT("SequenceDoor initialized - StartOpen: %s"), bStartOpen ? TEXT("YES") : TEXT("NO"));
}

void ASequenceDoorActor::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    // Vérifier si c'est le joueur
    if (!OtherActor || !OtherActor->IsA(ACharacter::StaticClass()))
        return;

    // Si le joueur est déjà entré, ne rien faire
    if (bPlayerHasEntered)
        return;

    bPlayerHasEntered = true;

    UE_LOG(LogTemp, Warning, TEXT("Player entered trigger! Closing door..."));

    // Fermer la porte
    CloseDoor();

    // Démarrer le puzzle après un court délai
    if (PuzzleManager)
    {
        FTimerHandle StartPuzzleHandle;
        GetWorld()->GetTimerManager().SetTimer(
            StartPuzzleHandle,
            [this]()
            {
                PuzzleManager->StartPuzzle();
            },
            AnimationDuration + 0.5f, 
            false
        );
    }
}

void ASequenceDoorActor::CloseDoor()
{
    if (!bIsOpen || bIsAnimating)
        return;

    bIsAnimating = true;
    bIsOpen = false;

    // Jouer le son
    if (CloseSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, CloseSound, GetActorLocation());
    }

    // Initialiser l'animation
    LerpAlpha = 0.f;
    StartRotation = DoorMesh->GetRelativeRotation();
    TargetRotation = ClosedRotation;

    GetWorld()->GetTimerManager().SetTimer(
        LerpTimerHandle,
        this,
        &ASequenceDoorActor::UpdateDoorAnimation,
        0.016f,  // 60 FPS
        true
    );

    UE_LOG(LogTemp, Log, TEXT("Door closing..."));
}

void ASequenceDoorActor::OpenDoor()
{
    if (bIsOpen || bIsAnimating)
        return;

    bIsAnimating = true;
    bIsOpen = true;

    // Jouer le son
    if (OpenSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, OpenSound, GetActorLocation());
    }

    // Initialiser l'animation
    LerpAlpha = 0.f;
    StartRotation = DoorMesh->GetRelativeRotation();
    TargetRotation = OpenRotation;

    // Démarrer le timer d'animation
    GetWorld()->GetTimerManager().SetTimer(
        LerpTimerHandle,
        this,
        &ASequenceDoorActor::UpdateDoorAnimation,
        0.016f,  // 60 FPS
        true
    );

    UE_LOG(LogTemp, Log, TEXT("Door opening..."));
}

void ASequenceDoorActor::UpdateDoorAnimation()
{
    // Incrémenter alpha
    LerpAlpha += GetWorld()->GetDeltaSeconds() / AnimationDuration;

    if (LerpAlpha >= 1.f)
    {
        // Animation terminée
        CompleteDoorAnimation();
    }
    else
    {
        // Interpolation smooth
        float SmoothAlpha = FMath::SmoothStep(0.f, 1.f, LerpAlpha);
        FRotator NewRotation = FMath::Lerp(StartRotation, TargetRotation, SmoothAlpha);
        DoorMesh->SetRelativeRotation(NewRotation);
    }
}

void ASequenceDoorActor::CompleteDoorAnimation()
{
    // Stop timer
    GetWorld()->GetTimerManager().ClearTimer(LerpTimerHandle);

    // Set final rotation
    LerpAlpha = 1.f;
    DoorMesh->SetRelativeRotation(TargetRotation);

    bIsAnimating = false;

    // Call events
    if (bIsOpen)
    {
        OnDoorOpened();
        UE_LOG(LogTemp, Log, TEXT("Door fully opened!"));
    }
    else
    {
        OnDoorClosed();
        UE_LOG(LogTemp, Log, TEXT("Door fully closed!"));
    }
}