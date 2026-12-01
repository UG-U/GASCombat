// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/ProgressionDataAsset.h"
#include "AbilitySystem/GASAttributeSet.h"
#include "GASGameplayTags.h"

UProgressionDataAsset::UProgressionDataAsset()
{
	// 默认四个主属性，避免未配置时无法加点
	FAttributeUpgradeEntry Strength;
	Strength.AttributeTag = GASGameplayTags::Attributes_Primary_Strength;
	Strength.Attribute = UGASAttributeSet::GetStrengthAttribute();
	UpgradableAttributes.Add(Strength);

	FAttributeUpgradeEntry Intelligence;
	Intelligence.AttributeTag = GASGameplayTags::Attributes_Primary_Intelligence;
	Intelligence.Attribute = UGASAttributeSet::GetIntelligenceAttribute();
	UpgradableAttributes.Add(Intelligence);

	FAttributeUpgradeEntry Resistance;
	Resistance.AttributeTag = GASGameplayTags::Attributes_Primary_Resistance;
	Resistance.Attribute = UGASAttributeSet::GetResistanceAttribute();
	UpgradableAttributes.Add(Resistance);

	FAttributeUpgradeEntry Vigar;
	Vigar.AttributeTag = GASGameplayTags::Attributes_Primary_Vigar;
	Vigar.Attribute = UGASAttributeSet::GetVigarAttribute();
	UpgradableAttributes.Add(Vigar);
}

float UProgressionDataAsset::GetXPToNext(int32 Level) const
{
	if (Level >= MaxLevel)
	{
		return 0.f;
	}

	if (LevelTable)
	{
		const FName RowName(*FString::FromInt(Level));
		if (const FLevelProgressionRow* Row = LevelTable->FindRow<FLevelProgressionRow>(RowName, TEXT("Progression"), false))
		{
			return Row->XPToNext;
		}
	}

	// 兜底曲线，保证没配表也能跑
	return FMath::RoundToFloat(100.f * FMath::Pow(static_cast<float>(Level), 1.3f) / 10.f) * 10.f;
}

float UProgressionDataAsset::GetXPReward(FGameplayTag EnemyType, int32 EnemyLevel) const
{
	if (EnemyRewardTable)
	{
		TArray<FEnemyRewardRow*> Rows;
		EnemyRewardTable->GetAllRows<FEnemyRewardRow>(TEXT("Reward"), Rows);
		for (const FEnemyRewardRow* Row : Rows)
		{
			if (!Row || Row->EnemyLevel != EnemyLevel)
			{
				continue;
			}
			if (!EnemyType.IsValid() || Row->EnemyType == EnemyType)
			{
				return Row->XPReward;
			}
		}
	}

	return FMath::RoundToFloat(20.f * FMath::Pow(static_cast<float>(FMath::Max(1, EnemyLevel)), 1.2f));
}

const FAttributeUpgradeEntry* UProgressionDataAsset::FindAttributeEntry(FGameplayTag AttributeTag) const
{
	return UpgradableAttributes.FindByPredicate(
		[AttributeTag](const FAttributeUpgradeEntry& Entry)
		{
			return Entry.AttributeTag == AttributeTag;
		});
}
