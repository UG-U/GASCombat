// Fill out your copyright notice in the Description page of Project Settings.


#include "MMC/MMC_Armor.h"
#include <AbilitySystem/GASAttributeSet.h>

UMMC_Armor::UMMC_Armor()
{
	CaptureDef.AttributeToCapture = UGASAttributeSet::GetResistanceAttribute();
	CaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	CaptureDef.bSnapshot = false;
	RelevantAttributesToCapture.Add(CaptureDef);
}

float UMMC_Armor::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Resistance = GetCapturedMagnitude(CaptureDef, Spec);
	return 5.f + 1.2f * Resistance + 0.5f * GetSourceLevel(Spec);
}
