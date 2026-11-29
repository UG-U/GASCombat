// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TimerManager.h"
#include "Engine/NetSerialization.h"
#include "GameFramework/Character.h"
#include"AbilitySystemInterface.h"
#include"Interface/CombatInterface.h"
#include <GenericTeamAgentInterface.h>
#include "GASCharacterBase.generated.h"


class UAbilitySystemComponent;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;
class UStaticMeshComponent;
class UAnimMontage;
class UHitReactDataAsset;
struct FEffectProperties;
struct FOnAttributeChangeData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeathSignature, AActor*, Killer);

UCLASS()
class GASCOMBAT_API AGASCharacterBase : public ACharacter, public IAbilitySystemInterface, public ICombatInterface, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:
	AGASCharacterBase();

	virtual void Tick(float DeltaTime) override;

	virtual FGenericTeamId GetGenericTeamId() const override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UAttributeSet> AttributeSet;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent()const override;

	virtual UAttributeSet* GetAttributeSet() const { return AttributeSet; }

	void InitialAttributes();

	void AddCharacterAbilities();

	/* ---------------- 死亡 / 受击 ---------------- */

	virtual void Die(AActor* Killer) override;
	virtual bool IsDead() const override;

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayHitReact(uint8 DirectionIndex);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(BlueprintAssignable, Category = "Combat")
	FOnDeathSignature OnDeath;

	UPROPERTY(EditAnywhere,Category="Attributes")
	TSubclassOf<UGameplayEffect>VitalAttributes;

	UPROPERTY(EditAnywhere, Category = "Attributes")
	TSubclassOf<UGameplayEffect>PrimaryAttributes;

	UPROPERTY(EditAnywhere, Category = "Attributes")
	TSubclassOf<UGameplayEffect>SecondaryAttributes;

	// 每秒回蓝 GE（Infinite + Period），只应用一次
	UPROPERTY(EditAnywhere, Category = "Attributes")
	TSubclassOf<UGameplayEffect> ManaRegenEffect;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnRep_Dead();

	virtual void OnDeathVisuals();

	void BindAttributeDelegates();

	void HandleOutOfHealth(const FEffectProperties& Props);

	void HandleDamaged(const FEffectProperties& Props);

	//冗余的第三级兜底，测试使用，若完成则可删去
	UPROPERTY(EditDefaultsOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> HitReactMontage;

	// 四方向受击配置；
	UPROPERTY(EditDefaultsOnly, Category = "Combat|Animation")
	TObjectPtr<UHitReactDataAsset> HitReactData;

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> DeathMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	bool bUseHitReact = true;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float HitReactCooldown = 0.25f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float CorpseLifeSpan = 3.f;

	UPROPERTY(ReplicatedUsing = OnRep_Dead, BlueprintReadOnly, Category = "Combat")
	bool bDead = false;

	bool bDelegatesBound = false;
	float LastHitReactTime = -100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Team")
	FGenericTeamId TeamId;


	//技能列表
	UPROPERTY(EditAnywhere,Category="GameplayAbility")
	TArray<TSubclassOf<UGameplayAbility>> AbilityLists;

public:
	// 命中反馈：特效、飘字、顿帧（纯表现，不参与服务器结算）
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_OnHitFeedback(AActor* Victim, FVector_NetQuantize Location, float Damage, bool bCrit);

	void ApplyLocalHitstop(float Duration, float Dilation);

protected:
	FTimerHandle HitstopTimer;
};
