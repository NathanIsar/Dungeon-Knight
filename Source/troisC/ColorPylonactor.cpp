// Fill out your copyright notice in the Description page of Project Settings.

#include "ColorPylonActor.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AColorPylonActor::AColorPylonActor()
{
    PrimaryActorTick.bCanEverTick = false;

    // Create pylon mesh
    PylonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PylonMesh"));
    PylonMesh->SetupAttachment(RootComponent);
    
    // Configuration de la collision pour l'interaction
    PylonMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    PylonMesh->SetCollisionProfileName(TEXT("BlockAll"));
    PylonMesh->SetGenerateOverlapEvents(true);
    
    InteractionFeedback.InteractionPrompt = FText::FromString("Press E to activate");
}

void AColorPylonActor::BeginPlay()
{
    Super::BeginPlay();
    
    if (PylonMesh && PylonMesh->GetMaterial(0))
    {
        UE_LOG(LogTemp, Warning, TEXT("=== PYLON %d INITIALIZATION ==="), static_cast<int32>(PylonColor));
        
        DynamicMaterial = UMaterialInstanceDynamic::Create(PylonMesh->GetMaterial(0), this);
        if (DynamicMaterial)
        {
            PylonMesh->SetMaterial(0, DynamicMaterial);
            UE_LOG(LogTemp, Warning, TEXT("Dynamic material created successfully"));

            // Définir la couleur de base dès le début
            FLinearColor PylonBaseColor = GetColorForPylon();
            DynamicMaterial->SetVectorParameterValue(BaseColorParameterName, PylonBaseColor);
            
            UE_LOG(LogTemp, Warning, TEXT("Setting Base Color parameter '%s' to: R=%.2f G=%.2f B=%.2f"), 
                *BaseColorParameterName.ToString(),
                PylonBaseColor.R, PylonBaseColor.G, PylonBaseColor.B);
            
            // Vérifier si le paramètre existe
            FLinearColor TestColor;
            if (DynamicMaterial->GetVectorParameterValue(BaseColorParameterName, TestColor))
            {
                UE_LOG(LogTemp, Warning, TEXT("Base Color parameter found and set!"));
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("Base Color parameter '%s' NOT FOUND in material!"), *BaseColorParameterName.ToString());
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Failed to create dynamic material!"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("PylonMesh or Material is NULL!"));
    }

    // Démarrer éteint
    DeactivatePylon();

    // Désactiver l'interaction au début
    bCanPlayerInteract = false;
}

void AColorPylonActor::Interact_Implementation(AActor* Interactor)
{
    if (!CanInteract_Implementation())
        return;

    // Le joueur a cliqué sur ce pylône
    ActivatePylon(true);

    // Notifier le puzzle manager
    OnPylonActivated.Broadcast(PylonColor);

    // Call base implementation
    Super::Interact_Implementation(Interactor);

    UE_LOG(LogTemp, Log, TEXT("Player clicked pylon: %d"), static_cast<int32>(PylonColor));
}

bool AColorPylonActor::CanInteract_Implementation() const
{
    return Super::CanInteract_Implementation() && bCanPlayerInteract && !bIsActive;
}

void AColorPylonActor::ActivatePylon(bool bPlaySound)
{
    if (bIsActive)
    {
        UE_LOG(LogTemp, Warning, TEXT("Pylon %d already active, ignoring"), static_cast<int32>(PylonColor));
        return;
    }

    bIsActive = true;
    
    UE_LOG(LogTemp, Warning, TEXT("=== ACTIVATING PYLON %d ==="), static_cast<int32>(PylonColor));
    
    if (DynamicMaterial)
    {
        DynamicMaterial->SetScalarParameterValue(IntensityParameterName, ActivatedIntensity);
        
        float TestValue;
        if (DynamicMaterial->GetScalarParameterValue(IntensityParameterName, TestValue))
        {
            UE_LOG(LogTemp, Warning, TEXT("Intensity parameter '%s' set to %.2f (read back: %.2f)"), 
                *IntensityParameterName.ToString(), ActivatedIntensity, TestValue);
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Intensity parameter '%s' NOT FOUND in material!"), *IntensityParameterName.ToString());
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicMaterial is NULL! Cannot activate pylon."));
    }

    // Jouer le son
    if (bPlaySound && ActivationSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, ActivationSound, GetActorLocation());
    }

    // Blueprint event
    OnPylonLit();

    // Auto-désactiver après un délai
    GetWorld()->GetTimerManager().SetTimer(
        DeactivateTimerHandle,
        this,
        &AColorPylonActor::AutoDeactivate,
        LightDuration,
        false
    );
}

void AColorPylonActor::DeactivatePylon()
{
    bIsActive = false;
    
    if (DynamicMaterial)
    {
        // Réduire l'intensité de l'émission
        DynamicMaterial->SetScalarParameterValue(IntensityParameterName, DeactivatedIntensity);
        
        UE_LOG(LogTemp, Log, TEXT("Pylon %d deactivated - Intensity set to %.2f"), 
            static_cast<int32>(PylonColor), DeactivatedIntensity);
    }

    // Blueprint event
    OnPylonDimmed();
}

void AColorPylonActor::SetInteractive(bool bCanInteract)
{
    bCanPlayerInteract = bCanInteract;

    if (bCanInteract)
    {
        InteractionFeedback.InteractionPrompt = FText::FromString("Press E to activate");
    }
    else
    {
        InteractionFeedback.InteractionPrompt = FText::FromString("Watch the sequence...");
    }

    UE_LOG(LogTemp, Log, TEXT("Pylon %d interactive: %s"), 
        static_cast<int32>(PylonColor), 
        bCanInteract ? TEXT("YES") : TEXT("NO"));
}

void AColorPylonActor::AutoDeactivate()
{
    DeactivatePylon();
}

FLinearColor AColorPylonActor::GetColorForPylon() const
{
    switch (PylonColor)
    {
        case EPylonColor::Red:
            return FLinearColor(1.0f, 0.0f, 0.0f, 1.0f);  // Rouge pur
        
        case EPylonColor::Green:
            return FLinearColor(0.0f, 1.0f, 0.0f, 1.0f);  // Vert pur
        
        case EPylonColor::Blue:
            return FLinearColor(0.0f, 0.0f, 1.0f, 1.0f);  // Bleu pur
        
        case EPylonColor::Yellow:
            return FLinearColor(1.0f, 1.0f, 0.0f, 1.0f);  // Jaune (Rouge + Vert)
        
        default:
            return FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);  // Blanc par défaut
    }
}