// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "EnemyRewardComponent.generated.h"

class UProgressionDataAsset;

/**
 * 敌人经验奖励配置：类型、等级、可选覆盖值。
 */
UCLASS(ClassGroup = (Combat), meta = (BlueprintSpawnableComponent))
class GASCOMBAT_API UEnemyRewardComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEnemyRewardComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reward")
	FGameplayTag EnemyType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reward")
	int32 Level = 1;

	// >0 时直接使用该值，忽略曲线
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reward")
	float XPRewardOverride = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Reward")
	bool bXPAwarded = false;

	UFUNCTION(BlueprintPure, Category = "Reward")
	float GetXPReward(const UProgressionDataAsset* ProgressionData) const;

	UFUNCTION(BlueprintCallable, Category = "Reward")
	void MarkXPAwarded() { bXPAwarded = true; }

	UFUNCTION(BlueprintPure, Category = "Reward")
	bool IsXPAwarded() const { return bXPAwarded; }
};
