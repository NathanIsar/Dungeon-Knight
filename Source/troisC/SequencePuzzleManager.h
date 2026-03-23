// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ColorPylonActor.h"
#include "SequencePuzzleManager.generated.h"

// Delegate pour notifier que le puzzle est résolu
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSequencePuzzleSolved);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSequenceFailed);

UCLASS()
class TROISC_API ASequencePuzzleManager : public AActor
{
    GENERATED_BODY()

public:
    ASequencePuzzleManager();
    
    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    void StartPuzzle();

protected:
    virtual void BeginPlay() override;

    // === CONFIGURATION ===
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Pylons")
    AColorPylonActor* RedPylon;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Pylons")
    AColorPylonActor* GreenPylon;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Pylons")
    AColorPylonActor* BluePylon;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Pylons")
    AColorPylonActor* YellowPylon;

    //(Rouge → Vert → Bleu → Rouge → Jaune)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Sequence")
    TArray<EPylonColor> CorrectSequence;

    // La porte à ouvrir
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Door")
    class ABaseInteractableActor* DoorToUnlock;

    // === SETTINGS ===

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Settings")
    float DelayBetweenPylons = 0.8f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Settings")
    float DelayBeforeStart = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Settings")
    bool bShowDebugMessages = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Settings")
    bool bResetOnError = true; 

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Settings")
    int32 MaxAttempts = 3; 

    // === FEEDBACK ===

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Audio")
    class USoundBase* SequenceStartSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Audio")
    class USoundBase* SuccessSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle|Audio")
    class USoundBase* ErrorSound;

    // === DELEGATES ===

    UPROPERTY(BlueprintAssignable, Category = "Puzzle")
    FOnSequencePuzzleSolved OnPuzzleSolved;

    UPROPERTY(BlueprintAssignable, Category = "Puzzle")
    FOnSequenceFailed OnSequenceFailed;

    // === BLUEPRINT EVENTS ===

    UFUNCTION(BlueprintImplementableEvent, Category = "Puzzle")
    void OnSequenceStarted();

    UFUNCTION(BlueprintImplementableEvent, Category = "Puzzle")
    void OnSequenceCompleted();

    UFUNCTION(BlueprintImplementableEvent, Category = "Puzzle")
    void OnPlayerInputStarted();

    UFUNCTION(BlueprintImplementableEvent, Category = "Puzzle")
    void OnPuzzleCompleted();

    UFUNCTION(BlueprintImplementableEvent, Category = "Puzzle")
    void OnPlayerMadeError();

    // === PUBLIC FUNCTIONS ===
    
    // Reset le puzzle
    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    void ResetPuzzle();

    // Obtenir le statut
    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Puzzle")
    bool IsPuzzleSolved() const { return bIsSolved; }

private:
    bool bIsSolved = false;
    bool bIsShowingSequence = false;
    bool bIsWaitingForInput = false;

    TArray<EPylonColor> PlayerSequence;
    int32 CurrentSequenceIndex = 0;
    int32 CurrentAttempt = 0;

    FTimerHandle SequenceTimerHandle;

    // Bind events
    void BindPylonEvents();

    // Callbacks
    UFUNCTION()
    void OnRedPylonActivated(EPylonColor Color);

    UFUNCTION()
    void OnGreenPylonActivated(EPylonColor Color);

    UFUNCTION()
    void OnBluePylonActivated(EPylonColor Color);

    UFUNCTION()
    void OnYellowPylonActivated(EPylonColor Color);
    
    void ShowSequence();
    void ShowNextPylon();
    
    void OnPlayerClickedPylon(EPylonColor ClickedColor);
    bool IsPlayerSequenceCorrect();

    // Enable/disable pylons
    void EnablePylonInteraction(bool bEnable);

    // Success/Failure
    void HandleSuccess();
    void HandleFailure();
    
    AColorPylonActor* GetPylonByColor(EPylonColor Color);
};