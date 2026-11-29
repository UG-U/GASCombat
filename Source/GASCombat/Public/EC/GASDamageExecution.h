// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "GASDamageExecution.generated.h"

/**
 * 伤害结算：基础伤害 × 攻击力 × 技能/连招倍率 × 暴击 × 护甲减伤。
 * 参数由 Ability 通过 SetByCaller 传入：
 *   Data.Damage.Base / Data.Damage.Multiplier / Data.Damage.Crit
 */
UCLASS()
class GASCOMBAT_API UGASDamageExecution : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()

public:
	UGASDamageExecution();

	virtual void Execute_Implementation(
		const FGameplayEffectCustomExecutionParameters& ExecutionParams,
		FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;
};
