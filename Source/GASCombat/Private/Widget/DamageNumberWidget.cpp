// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/DamageNumberWidget.h"
#include "Components/TextBlock.h"

void UDamageNumberWidget::PlayDamageNumber(float Damage, bool bCrit, const FLinearColor& Color)
{
	if (DamageText)
	{
		DamageText->SetText(FText::AsNumber(FMath::RoundToInt(Damage)));
		DamageText->SetColorAndOpacity(FSlateColor(Color));
	}

	OnPlayDamageNumber(Damage, bCrit);
}
