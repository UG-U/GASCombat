// Fill out your copyright notice in the Description page of Project Settings.


#include "MMC/MMC_SecondaryBase.h"
#include <Interface/CombatInterface.h>

int32 UMMC_SecondaryBase::GetSourceLevel(const FGameplayEffectSpec& Spec) const
{
	if (UObject* SourceObject = Spec.GetContext().GetSourceObject())
	{
		if (ICombatInterface* CombatSource = Cast<ICombatInterface>(SourceObject))
		{
			return FMath::Max(1, CombatSource->GetPlayerLevel());
		}
	}
	return 1;
}

float UMMC_SecondaryBase::GetCapturedMagnitude(
	const FGameplayEffectAttributeCaptureDefinition& CaptureDef,
	const FGameplayEffectSpec& Spec) const
{
	FAggregatorEvaluateParameters EvaluateParameters;//创建一个聚合器评估参数结构体，这是一个轻量级的配置包裹，用来告诉 GAS：“我要用哪些标签信息作为条件去读取属性值”。
	//Spec.CapturedSourceTags 包含了 GE 应用时来源方（施法者）身上所有 GameplayTag 的集合。.GetAggregatedTags() 返回一个指针，指向一个经过聚合（考虑 Tag 继承关系、GE 临时授予的 Tag 等）的最终 Tag 容器。
	EvaluateParameters.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvaluateParameters.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	float Magnitude = 0.f;//不是 UE 里设置的初始值，而是一个空箱子，即将被填入运行时真正的属性值。声明一个运行时变量当空箱子，0 是兜底值，拿的是经过 GE 叠加后的最终当前值
	GetCapturedAttributeMagnitude(CaptureDef, Spec, EvaluateParameters, Magnitude);//获取捕获的属性值
	return FMath::Max(0.f, Magnitude);
}
