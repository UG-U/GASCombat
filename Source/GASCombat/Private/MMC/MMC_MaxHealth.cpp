// Fill out your copyright notice in the Description page of Project Settings.


#include "MMC/MMC_MaxHealth.h"
#include <AbilitySystem/GASAttributeSet.h>
#include <Interface/CombatInterface.h>

UMMC_MaxHealth::UMMC_MaxHealth()
{
	CaptureDef.AttributeToCapture = UGASAttributeSet::GetVigarAttribute();//属性捕获
	CaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;//属性来源
	CaptureDef.bSnapshot = false;//不进行快照，让捕获值随属性变化而实时变化
	RelevantAttributesToCapture.Add(CaptureDef);//将此捕获定义注册到 RelevantAttributesToCapture 列表中
	//这样 GE 应用前，系统会自动抓取该属性的值并缓存到 Spec 中
}

float UMMC_MaxHealth::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Vigar = GetCapturedMagnitude(CaptureDef, Spec);
	return 80.f + 1.5f * (Vigar + 2) + 5.f * GetSourceLevel(Spec);
}


