// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DamageNumberWidget.generated.h"

class UTextBlock;

UCLASS()
class GASCOMBAT_API UDamageNumberWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void PlayDamageNumber(float Damage, bool bCrit, const FLinearColor& Color);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Damage")
	void OnPlayDamageNumber(float Damage, bool bCrit);

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> DamageText;
};
