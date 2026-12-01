// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "AttributeSet.h"
#include "ProgressionDataAsset.generated.h"

class UNiagaraSystem;
class USoundBase;

USTRUCT(BlueprintType)
struct FLevelProgressionRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression")
	int32 Level = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression")
	float XPToNext = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression")
	int32 AttributePoints = 3;
};

USTRUCT(BlueprintType)
struct FEnemyRewardRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reward")
	FGameplayTag EnemyType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reward")
	int32 EnemyLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reward")
	float XPReward = 20.f;
};

USTRUCT(BlueprintType)
struct FAttributeUpgradeEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	FGameplayTag AttributeTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	FGameplayAttribute Attribute;

	// 0 = 不限制
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	float MaxPoints = 0.f;
};

/**
 * 成长配置：等级曲线、敌人经验、可加点属性。
 * 所有数值都可在 DataTable / DataAsset 里改，不需要改代码。
 */
UCLASS()
class GASCOMBAT_API UProgressionDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UProgressionDataAsset();

	UPROPERTY(EditDefaultsOnly, Category = "Progression")
	TObjectPtr<UDataTable> LevelTable;

	UPROPERTY(EditDefaultsOnly, Category = "Progression")
	TObjectPtr<UDataTable> EnemyRewardTable;

	UPROPERTY(EditDefaultsOnly, Category = "Progression")
	int32 MaxLevel = 10;

	UPROPERTY(EditDefaultsOnly, Category = "Progression")
	int32 PointsPerLevel = 3;

	UPROPERTY(EditDefaultsOnly, Category = "Progression")
	TArray<FAttributeUpgradeEntry> UpgradableAttributes;

	/** 升到下一级所需经验；满级返回 0 */
	float GetXPToNext(int32 Level) const;

	/** 敌人经验；EnemyType 为空时按等级匹配 */
	float GetXPReward(FGameplayTag EnemyType, int32 EnemyLevel) const;

	const FAttributeUpgradeEntry* FindAttributeEntry(FGameplayTag AttributeTag) const;
};
