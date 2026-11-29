// Fill out your copyright notice in the Description page of Project Settings.


#include "MMC/MMC_MaxMana.h"
#include <AbilitySystem/GASAttributeSet.h>

UMMC_MaxMana::UMMC_MaxMana()
{
	CaptureDef.AttributeToCapture = UGASAttributeSet::GetIntelligenceAttribute();
	CaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	CaptureDef.bSnapshot = false;
	RelevantAttributesToCapture.Add(CaptureDef);
}

float UMMC_MaxMana::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Intelligence = GetCapturedMagnitude(CaptureDef, Spec);
	return 50.f + 2.f * (Intelligence + 2.f) + 2.f * GetSourceLevel(Spec);
}
