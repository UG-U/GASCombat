// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMC_SecondaryBase.generated.h"

/**
 * 次要属性 MMC 基类：统一处理等级读取与属性捕获。
 */
UCLASS(Abstract)
class GASCOMBAT_API UMMC_SecondaryBase : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

protected:
	/** 从 GE 的 SourceObject 上取角色等级；为空时回退 1 */
	int32 GetSourceLevel(const FGameplayEffectSpec& Spec) const;

	/** 捕获属性并做非负保护 */
	float GetCapturedMagnitude(const FGameplayEffectAttributeCaptureDefinition& CaptureDef,
		const FGameplayEffectSpec& Spec) const;
};
