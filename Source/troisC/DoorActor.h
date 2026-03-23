// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Baseinteractableactor.h"
#include "DoorActor.generated.h"


UENUM(BlueprintType)
enum class EDoorState : uint8
{
    Closed UMETA(DisplayName = "Closed"),
    Opening UMETA(DisplayName = "Opening"),
    Open UMETA(DisplayName = "Open"),
    Closing UMETA(DisplayName = "Closing")
};

UCLASS()
class TROISC_API ADoorActor : public ABaseInteractableActor
{
    GENERATED_BODY()
    
public:
    ADoorActor();

    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual bool CanInteract_Implementation() const override;
    
    UFUNCTION(BlueprintCallable, Category = "Door")
    void UnlockAndOpen();
    
    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Door")
    EDoorState GetDoorState() const { return DoorState; }

protected:
    virtual void BeginPlay() override;

    // Door specific settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    EDoorState DoorState = EDoorState::Closed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    float OpenAngle = 90.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    float OpenDuration = 2.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    bool bRequiresKey = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (EditCondition = "bRequiresKey"))
    FName RequiredKeyID = "DefaultKey";

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    bool bAutoClose = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (EditCondition = "bAutoClose"))
    float AutoCloseDelay = 3.f;

    // Components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
    class UStaticMeshComponent* DoorFrame;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
    class UStaticMeshComponent* DoorMesh;

    // Blueprint events
    UFUNCTION(BlueprintImplementableEvent, Category = "Door")
    void OnDoorOpened();

    UFUNCTION(BlueprintImplementableEvent, Category = "Door")
    void OnDoorClosed();

    UFUNCTION(BlueprintImplementableEvent, Category = "Door")
    void OnDoorLocked();
    
    // Sons
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Audio")
    class USoundBase* OpenSound;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Audio")
    class USoundBase* CloseSound;

private:
    FTimerHandle AutoCloseTimerHandle;
    FTimerHandle AnimationTimerHandle;  
    FRotator ClosedRotation;
    FRotator OpenRotation;
    
    FTimerHandle LerpTimerHandle;
    float LerpAlpha;
    FRotator StartRotation;
    FRotator TargetRotation;

    UFUNCTION()
    void OpenDoor();

    UFUNCTION()
    void CloseDoor();
    
    void UpdateOpenAnimation();
    void UpdateCloseAnimation();

    void ScheduleAutoClose();
    bool CheckHasKey(AActor* Interactor);
};