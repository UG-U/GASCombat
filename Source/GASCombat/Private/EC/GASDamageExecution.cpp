// Fill out your copyright notice in the Description page of Project Settings.


#include "EC/GASDamageExecution.h"
#include "AbilitySystem/GASAttributeSet.h"
#include "GASGameplayTags.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"

struct FGASDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower);
	DECLARE_ATTRIBUTE_CAPTUREDEF(Armor);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CritDamage);

	FGASDamageStatics()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UGASAttributeSet, AttackPower, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UGASAttributeSet, Armor, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UGASAttributeSet, CritDamage, Source, false);
	}
};

static const FGASDamageStatics& DamageStatics()
{
	static FGASDamageStatics Statics;
	return Statics;
}

UGASDamageExecution::UGASDamageExecution()
{
	RelevantAttributesToCapture.Add(DamageStatics().AttackPowerDef);
	RelevantAttributesToCapture.Add(DamageStatics().ArmorDef);
	RelevantAttributesToCapture.Add(DamageStatics().CritDamageDef);
}

void UGASDamageExecution::Execute_Implementation(
	const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	FAggregatorEvaluateParameters EvalParams;
	EvalParams.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvalParams.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	float AttackPower = 0.f;
	float Armor = 0.f;
	float CritDamage = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().AttackPowerDef, EvalParams, AttackPower);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().ArmorDef, EvalParams, Armor);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CritDamageDef, EvalParams, CritDamage);

	AttackPower = FMath::Max(0.f, AttackPower);
	Armor = FMath::Max(0.f, Armor);
	CritDamage = FMath::Max(0.f, CritDamage);

	const float Base = Spec.GetSetByCallerMagnitude(GASGameplayTags::Data_Damage_Base, true, 0.f);
	const float Multiplier = Spec.GetSetByCallerMagnitude(GASGameplayTags::Data_Damage_Multiplier, false, 1.f);
	const bool bCrit = Spec.GetSetByCallerMagnitude(GASGameplayTags::Data_Damage_Crit, false, 0.f) > 0.f;

	const float AttackScale = 1.f + AttackPower * 0.01f;
	const float RawDamage = Base * AttackScale * Multiplier;
	const float CritScale = bCrit ? FMath::Max(1.f, CritDamage / 100.f) : 1.f;
	const float Mitigation = 100.f / (100.f + Armor);
	const float FinalDamage = FMath::Max(1.f, RawDamage * CritScale * Mitigation);

	FGameplayModifierEvaluatedData DamageData(
		UGASAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, -FinalDamage);
	OutExecutionOutput.AddOutputModifier(DamageData);
}
