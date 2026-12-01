// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include"AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "GASPlayerState.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;
class UProgressionDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnExperienceChangedSignature, float, NewExperience, float, XPToNext);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLevelChangedSignature, int32, NewLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributePointsChangedSignature, int32, NewPoints);
/**
 * 
 */
UCLASS()
class GASCOMBAT_API AGASPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AGASPlayerState();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UAttributeSet> AttributeSet;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent()const override;

	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps)const override;
	//获取玩家等级
	FORCEINLINE int32 GetPlayerLevel() { return Level; };

	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_Level)
	int32 Level = 1;

	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_Experience)
	float Experience = 0.f;

	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_AttributePoints)
	int32 AttributePoints = 0;

	/** 客户端用的下一级经验缓存（服务器算好复制下来） */
	UPROPERTY(ReplicatedUsing = OnRep_XPToNextCache)
	float XPToNextCache = 100.f;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Experience")
	FOnExperienceChangedSignature OnExperienceChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Experience")
	FOnLevelChangedSignature OnLevelChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Experience")
	FOnAttributePointsChangedSignature OnAttributePointsChanged;

	UPROPERTY()
	TObjectPtr<UProgressionDataAsset> ProgressionData;

	UFUNCTION()
	void OnRep_Level(int32 OldLevel);
	UFUNCTION()
	void OnRep_Experience();
	UFUNCTION()
	void OnRep_AttributePoints();
	UFUNCTION()
	void OnRep_XPToNextCache();

	/** 升到下一级所需经验；满级返回 0 */
	UFUNCTION(BlueprintPure, Category = "GAS|Experience")
	float GetXPToNextLevel() const;

	/** 服务器：设置成长配置（GameMode PostLogin 调用） */
	void SetProgressionData(UProgressionDataAsset* InData);
	UProgressionDataAsset* GetProgressionData() const { return ProgressionData; }

	/** 服务器：加经验并处理连续升级 */
	void AddExperience(float Amount, FGameplayTag Source = FGameplayTag());

	/** 服务器：消耗 1 点属性点；返回是否成功 */
	UFUNCTION(BlueprintCallable, Category = "GAS|Experience")
	bool TrySpendAttributePoint(FGameplayTag AttributeTag);
	

};
