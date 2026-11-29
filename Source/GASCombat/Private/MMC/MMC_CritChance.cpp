// Fill out your copyright notice in the Description page of Project Settings.


#include "MMC/MMC_CritChance.h"
#include <AbilitySystem/GASAttributeSet.h>

UMMC_CritChance::UMMC_CritChance()
{
	CaptureDef.AttributeToCapture = UGASAttributeSet::GetIntelligenceAttribute();
	CaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	CaptureDef.bSnapshot = false;
	RelevantAttributesToCapture.Add(CaptureDef);
}

float UMMC_CritChance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Intelligence = GetCapturedMagnitude(CaptureDef, Spec);
	return FMath::Clamp(5.f + 0.3f * Intelligence + 0.2f * GetSourceLevel(Spec), 0.f, 60.f);
}
