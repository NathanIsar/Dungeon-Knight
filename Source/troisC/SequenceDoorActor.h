// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseInteractableActor.h"
#include "SequenceDoorActor.generated.h"

UCLASS()
class TROISC_API ASequenceDoorActor : public ABaseInteractableActor
{
    GENERATED_BODY()

public:
    ASequenceDoorActor();

    // Fermer la porte
    UFUNCTION(BlueprintCallable, Category = "Door")
    void CloseDoor();

    // Ouvrir la porte
    UFUNCTION(BlueprintCallable, Category = "Door")
    void OpenDoor();

protected:
    virtual void BeginPlay() override;

    // Door settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    float OpenAngle = 90.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    float AnimationDuration = 2.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    bool bStartOpen = true;

    // Components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
    class UStaticMeshComponent* DoorFrame;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
    class UStaticMeshComponent* DoorMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
    class UBoxComponent* TriggerBox;

    // Référence au puzzle manager
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    class ASequencePuzzleManager* PuzzleManager;

    // Sons
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Audio")
    class USoundBase* OpenSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Audio")
    class USoundBase* CloseSound;

    // Blueprint events
    UFUNCTION(BlueprintImplementableEvent, Category = "Door")
    void OnDoorOpened();

    UFUNCTION(BlueprintImplementableEvent, Category = "Door")
    void OnDoorClosed();

private:
    bool bIsOpen = true;
    bool bIsAnimating = false;
    bool bPlayerHasEntered = false;

    FRotator OpenRotation;
    FRotator ClosedRotation;

    // Animation
    FTimerHandle LerpTimerHandle;
    float LerpAlpha;
    FRotator StartRotation;
    FRotator TargetRotation;

    void UpdateDoorAnimation();
    void CompleteDoorAnimation();

    // Trigger callback
    UFUNCTION()
    void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
};