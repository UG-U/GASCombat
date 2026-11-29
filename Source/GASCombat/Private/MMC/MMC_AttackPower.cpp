// Fill out your copyright notice in the Description page of Project Settings.


#include "MMC/MMC_AttackPower.h"
#include <AbilitySystem/GASAttributeSet.h>

UMMC_AttackPower::UMMC_AttackPower()
{
	CaptureDef.AttributeToCapture = UGASAttributeSet::GetStrengthAttribute();
	CaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	CaptureDef.bSnapshot = false;
	RelevantAttributesToCapture.Add(CaptureDef);
}

float UMMC_AttackPower::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Strength = GetCapturedMagnitude(CaptureDef, Spec);
	return 10.f + 3.f * Strength + 6.f * GetSourceLevel(Spec);
}
