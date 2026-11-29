// Fill out your copyright notice in the Description page of Project Settings.


#include "MMC/MMC_RegenMana.h"
#include <AbilitySystem/GASAttributeSet.h>

UMMC_RegenMana::UMMC_RegenMana()
{
	CaptureDef.AttributeToCapture = UGASAttributeSet::GetIntelligenceAttribute();
	CaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	CaptureDef.bSnapshot = false;
	RelevantAttributesToCapture.Add(CaptureDef);
}

float UMMC_RegenMana::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Intelligence = GetCapturedMagnitude(CaptureDef, Spec);
	return 2.f + 0.2f * Intelligence + 0.2f * GetSourceLevel(Spec);
}
