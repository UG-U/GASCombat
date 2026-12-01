// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayEffect/EnemyRewardComponent.h"
#include "DataAsset/ProgressionDataAsset.h"

UEnemyRewardComponent::UEnemyRewardComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

float UEnemyRewardComponent::GetXPReward(const UProgressionDataAsset* ProgressionData) const
{
	if (XPRewardOverride > 0.f)
	{
		return XPRewardOverride;
	}

	if (ProgressionData)
	{
		return ProgressionData->GetXPReward(EnemyType, Level);
	}

	return FMath::RoundToFloat(20.f * FMath::Pow(static_cast<float>(FMath::Max(1, Level)), 1.2f));
}
