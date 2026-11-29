// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MMC/MMC_SecondaryBase.h"
#include "MMC_MaxHealth.generated.h"

/**
 * 
 */
UCLASS()
class GASCOMBAT_API UMMC_MaxHealth : public UMMC_SecondaryBase
{
	GENERATED_BODY()
	
public:
	UMMC_MaxHealth();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec)const override;


private:

	FGameplayEffectAttributeCaptureDefinition CaptureDef;
};
