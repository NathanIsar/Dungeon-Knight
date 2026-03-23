// Fill out your copyright notice in the Description page of Project Settings.

#include "SequencePuzzleManager.h"
#include "BaseInteractableActor.h"
#include "Kismet/GameplayStatics.h"
#include "SequenceDoorActor.h"
#include "TimerManager.h"

ASequencePuzzleManager::ASequencePuzzleManager()
{
    PrimaryActorTick.bCanEverTick = false;

    // Séquence par défaut : Rouge → Vert → Bleu → Rouge → Jaune
    CorrectSequence = {
        EPylonColor::Red,
        EPylonColor::Green,
        EPylonColor::Blue,
        EPylonColor::Red,
        EPylonColor::Yellow
    };
}

void ASequencePuzzleManager::BeginPlay()
{
    Super::BeginPlay();

    // Validate setup
    if (!RedPylon || !GreenPylon || !BluePylon || !YellowPylon)
    {
        UE_LOG(LogTemp, Error, TEXT("SequencePuzzleManager: Missing pylon references!"));
        return;
    }

    if (!DoorToUnlock)
    {
        UE_LOG(LogTemp, Warning, TEXT("SequencePuzzleManager: No door assigned!"));
    }

    // Bind events
    BindPylonEvents();

    // Désactiver l'interaction au début
    EnablePylonInteraction(false);
}

void ASequencePuzzleManager::BindPylonEvents()
{
    if (RedPylon)
        RedPylon->OnPylonActivated.AddDynamic(this, &ASequencePuzzleManager::OnRedPylonActivated);

    if (GreenPylon)
        GreenPylon->OnPylonActivated.AddDynamic(this, &ASequencePuzzleManager::OnGreenPylonActivated);

    if (BluePylon)
        BluePylon->OnPylonActivated.AddDynamic(this, &ASequencePuzzleManager::OnBluePylonActivated);

    if (YellowPylon)
        YellowPylon->OnPylonActivated.AddDynamic(this, &ASequencePuzzleManager::OnYellowPylonActivated);
}

void ASequencePuzzleManager::StartPuzzle()
{
    if (bIsSolved)
    {
        UE_LOG(LogTemp, Warning, TEXT("Puzzle already solved!"));
        return;
    }

    UE_LOG(LogTemp, Log, TEXT("=== PUZZLE STARTED ==="));

    CurrentAttempt++;
    
    EnablePylonInteraction(false);
    
    PlayerSequence.Empty();
    CurrentSequenceIndex = 0;
    
    if (SequenceStartSound)
    {
        UGameplayStatics::PlaySound2D(GetWorld(), SequenceStartSound);
    }

    // Blueprint event
    OnSequenceStarted();

    // Démarrer la séquence après un délai
    FTimerHandle StartDelayHandle;
    GetWorld()->GetTimerManager().SetTimer(
        StartDelayHandle,
        this,
        &ASequencePuzzleManager::ShowSequence,
        DelayBeforeStart,
        false
    );
}

void ASequencePuzzleManager::ShowSequence()
{
    bIsShowingSequence = true;
    CurrentSequenceIndex = 0;

    if (bShowDebugMessages)
    {
        UE_LOG(LogTemp, Log, TEXT("Showing sequence..."));
    }

    ShowNextPylon();
}

void ASequencePuzzleManager::ShowNextPylon()
{
    if (CurrentSequenceIndex >= CorrectSequence.Num())
    {
        bIsShowingSequence = false;
        bIsWaitingForInput = true;
        
        EnablePylonInteraction(true);

        OnSequenceCompleted();
        OnPlayerInputStarted();

        if (bShowDebugMessages)
        {
            UE_LOG(LogTemp, Log, TEXT("Sequence shown! Waiting for player input..."));
        }

        return;
    }
    
    EPylonColor CurrentColor = CorrectSequence[CurrentSequenceIndex];
    AColorPylonActor* Pylon = GetPylonByColor(CurrentColor);

    if (Pylon)
    {
        Pylon->ActivatePylon(true);

        if (bShowDebugMessages)
        {
            UE_LOG(LogTemp, Log, TEXT("Showing pylon: %d"), static_cast<int32>(CurrentColor));
        }
    }

    CurrentSequenceIndex++;
    
    GetWorld()->GetTimerManager().SetTimer(
        SequenceTimerHandle,
        this,
        &ASequencePuzzleManager::ShowNextPylon,
        DelayBetweenPylons,
        false
    );
}

void ASequencePuzzleManager::OnRedPylonActivated(EPylonColor Color)
{
    if (bIsWaitingForInput)
        OnPlayerClickedPylon(Color);
}

void ASequencePuzzleManager::OnGreenPylonActivated(EPylonColor Color)
{
    if (bIsWaitingForInput)
        OnPlayerClickedPylon(Color);
}

void ASequencePuzzleManager::OnBluePylonActivated(EPylonColor Color)
{
    if (bIsWaitingForInput)
        OnPlayerClickedPylon(Color);
}

void ASequencePuzzleManager::OnYellowPylonActivated(EPylonColor Color)
{
    if (bIsWaitingForInput)
        OnPlayerClickedPylon(Color);
}

void ASequencePuzzleManager::OnPlayerClickedPylon(EPylonColor ClickedColor)
{
    PlayerSequence.Add(ClickedColor);

    if (bShowDebugMessages)
    {
        UE_LOG(LogTemp, Log, TEXT("Player clicked: %d (Total: %d/%d)"),
            static_cast<int32>(ClickedColor),
            PlayerSequence.Num(),
            CorrectSequence.Num());
    }

    // Vérifier si c'est correct jusqu'ici
    int32 CurrentIndex = PlayerSequence.Num() - 1;
    if (PlayerSequence[CurrentIndex] != CorrectSequence[CurrentIndex])
    {
        // ERREUR !
        HandleFailure();
        return;
    }

    // Vérifier si la séquence est complète
    if (PlayerSequence.Num() == CorrectSequence.Num())
    {
        // SUCCESS !
        HandleSuccess();
    }
}

bool ASequencePuzzleManager::IsPlayerSequenceCorrect()
{
    if (PlayerSequence.Num() != CorrectSequence.Num())
        return false;

    for (int32 i = 0; i < PlayerSequence.Num(); i++)
    {
        if (PlayerSequence[i] != CorrectSequence[i])
            return false;
    }

    return true;
}

void ASequencePuzzleManager::HandleSuccess()
{
    bIsSolved = true;
    bIsWaitingForInput = false;

    // Désactiver l'interaction
    EnablePylonInteraction(false);

    // Jouer le son de succès
    if (SuccessSound)
    {
        UGameplayStatics::PlaySound2D(GetWorld(), SuccessSound);
    }

    // Ouvrir la porte
    if (DoorToUnlock)
    {
        UE_LOG(LogTemp, Warning, TEXT("Attempting to open door..."));
        
        // Essayer de caster en SequenceDoorActor
        ASequenceDoorActor* Door = Cast<ASequenceDoorActor>(DoorToUnlock);
        if (Door)
        {
            Door->OpenDoor();
            UE_LOG(LogTemp, Warning, TEXT("✓ Door opening command sent!"));
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("✗ DoorToUnlock is not a SequenceDoorActor! It's a %s"), 
                *DoorToUnlock->GetClass()->GetName());
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("✗ DoorToUnlock is NULL!"));
    }

    // Events
    OnPuzzleCompleted();
    OnPuzzleSolved.Broadcast();

    UE_LOG(LogTemp, Warning, TEXT("=== PUZZLE SOLVED! ==="));
}

void ASequencePuzzleManager::HandleFailure()
{
    bIsWaitingForInput = false;
    
    EnablePylonInteraction(false);
    
   
    UGameplayStatics::PlaySoundAtLocation(this, ErrorSound, GetActorLocation());
    

    // Blueprint event
    OnPlayerMadeError();
    OnSequenceFailed.Broadcast();

    UE_LOG(LogTemp, Warning, TEXT("Player made an error!"));

    // Vérifier le nombre de tentatives
    if (MaxAttempts > 0 && CurrentAttempt >= MaxAttempts)
    {
        UE_LOG(LogTemp, Error, TEXT("Max attempts reached! Puzzle locked."));
        return;
    }

    // Reset et recommencer
    if (bResetOnError)
    {
        FTimerHandle ResetDelayHandle;
        GetWorld()->GetTimerManager().SetTimer(
            ResetDelayHandle,
            [this]()
            {
                ResetPuzzle();
                StartPuzzle();
            },
            2.0f,
            false
        );
    }
}

void ASequencePuzzleManager::EnablePylonInteraction(bool bEnable)
{
    if (RedPylon) RedPylon->SetInteractive(bEnable);
    if (GreenPylon) GreenPylon->SetInteractive(bEnable);
    if (BluePylon) BluePylon->SetInteractive(bEnable);
    if (YellowPylon) YellowPylon->SetInteractive(bEnable);
}

void ASequencePuzzleManager::ResetPuzzle()
{
    PlayerSequence.Empty();
    CurrentSequenceIndex = 0;
    bIsShowingSequence = false;
    bIsWaitingForInput = false;

    // Clear timers
    GetWorld()->GetTimerManager().ClearTimer(SequenceTimerHandle);

    UE_LOG(LogTemp, Log, TEXT("Puzzle reset"));
}

AColorPylonActor* ASequencePuzzleManager::GetPylonByColor(EPylonColor Color)
{
    switch (Color)
    {
    case EPylonColor::Red:
        return RedPylon;
    case EPylonColor::Green:
        return GreenPylon;
    case EPylonColor::Blue:
        return BluePylon;
    case EPylonColor::Yellow:
        return YellowPylon;
    default:
        return nullptr;
    }
}