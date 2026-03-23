#include "InteractionWidget.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"

void UInteractionWidget::ShowPrompt(const FText& PromptText)
{
	if (PromptTextBlock)
	{
		PromptTextBlock->SetText(PromptText);
	}

	SetVisibility(ESlateVisibility::Visible);
	OnShowPrompt();
}

void UInteractionWidget::HidePrompt()
{
	SetVisibility(ESlateVisibility::Hidden);
	OnHidePrompt();
}

void UInteractionWidget::UpdatePromptText(const FText& NewText)
{
	if (PromptTextBlock)
	{
		PromptTextBlock->SetText(NewText);
	}

	OnPromptTextUpdated(NewText);
}

