// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseInteractableActor.h"
#include "ColorPylonActor.generated.h"

UENUM(BlueprintType)
enum class EPylonColor : uint8
{
    Red UMETA(DisplayName = "Rouge"),
    Green UMETA(DisplayName = "Vert"),
    Blue UMETA(DisplayName = "Bleu"),
    Yellow UMETA(DisplayName = "Jaune")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPylonActivated, EPylonColor, PylonColor);

UCLASS()
class TROISC_API AColorPylonActor : public ABaseInteractableActor
{
    GENERATED_BODY()

public:
    AColorPylonActor();

    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual bool CanInteract_Implementation() const override;

    UFUNCTION(BlueprintCallable, Category = "Pylon")
    void ActivatePylon(bool bPlaySound = true);

    UFUNCTION(BlueprintCallable, Category = "Pylon")
    void DeactivatePylon();

    UFUNCTION(BlueprintCallable, Category = "Pylon")
    void SetInteractive(bool bCanInteract);

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Pylon")
    EPylonColor GetPylonColor() const { return PylonColor; }

    UPROPERTY(BlueprintAssignable, Category = "Pylon")
    FOnPylonActivated OnPylonActivated;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pylon")
    EPylonColor PylonColor = EPylonColor::Red;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pylon")
    class UStaticMeshComponent* PylonMesh;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pylon|Audio")
    class USoundBase* ActivationSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pylon|Audio")
    class USoundBase* ErrorSound;
    
    UPROPERTY()
    class UMaterialInstanceDynamic* DynamicMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pylon|Material")
    FName BaseColorParameterName = "Base Color";

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pylon|Material")
    FName IntensityParameterName = "Intensity";

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pylon|Material")
    float ActivatedIntensity = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pylon|Material")
    float DeactivatedIntensity = 0.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pylon|Material")
    float LightDuration = 0.5f;

    // Blueprint events
    UFUNCTION(BlueprintImplementableEvent, Category = "Pylon")
    void OnPylonLit();

    UFUNCTION(BlueprintImplementableEvent, Category = "Pylon")
    void OnPylonDimmed();

private:
    bool bIsActive = false;
    bool bCanPlayerInteract = false;
    FTimerHandle DeactivateTimerHandle;

    void AutoDeactivate();
    FLinearColor GetColorForPylon() const;
};