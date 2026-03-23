#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InteractionWidget.generated.h"

/**
 * UI Widget for displaying interaction prompts
 */
UCLASS()
class TROISC_API UInteractionWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Show interaction prompt
	UFUNCTION(BlueprintCallable, Category = "Interaction UI")
	void ShowPrompt(const FText& PromptText);

	// Hide interaction prompt
	UFUNCTION(BlueprintCallable, Category = "Interaction UI")
	void HidePrompt();

	// Update prompt text
	UFUNCTION(BlueprintCallable, Category = "Interaction UI")
	void UpdatePromptText(const FText& NewText);

protected:
	// Blueprint implementable events for animations
	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction UI")
	void OnShowPrompt();

	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction UI")
	void OnHidePrompt();

	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction UI")
	void OnPromptTextUpdated(const FText& NewText);

	// Text block reference 
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UTextBlock* PromptTextBlock;

	// Background reference 
	UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
	class UImage* PromptBackground;
};
