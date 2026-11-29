// Fill out your copyright notice in the Description page of Project Settings.


#include "MMC/MMC_CritDamage.h"
#include <AbilitySystem/GASAttributeSet.h>

UMMC_CritDamage::UMMC_CritDamage()
{
	// 只依赖等级，不捕获属性
}

float UMMC_CritDamage::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	return 150.f + 2.f * GetSourceLevel(Spec);
}
