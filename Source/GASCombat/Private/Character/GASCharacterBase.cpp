// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/GASCharacterBase.h"
#include "UI/HUD/GASHUD.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include <Player/GASPlayerState.h>
#include <GameplayEffect.h>
#include"AbilitySystemComponent.h"
#include"AbilitySystem/GASAbilitySystemComponent.h"
#include"AbilitySystem/GASAttributeSet.h"
#include"GASGameplayTags.h"
#include "DataAsset/HitReactDataAsset.h"
#include "GameMode/GASGameMode.h"
#include"Components/CapsuleComponent.h"
#include"GameFramework/CharacterMovementComponent.h"
#include <Net/UnrealNetwork.h>

AGASCharacterBase::AGASCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	TeamId = FGenericTeamId(255);
}


UAbilitySystemComponent* AGASCharacterBase::GetAbilitySystemComponent() const
{
	if(AbilitySystemComponent) return AbilitySystemComponent;
	if (AGASPlayerState* PS = GetPlayerState<AGASPlayerState>())
	{
		return PS->GetAbilitySystemComponent();
	}
	return nullptr;
}

void AGASCharacterBase::InitialAttributes()
{
	FGameplayEffectContextHandle EffectContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	EffectContextHandle.AddSourceObject(this);
	

	FGameplayEffectSpecHandle PrimaryEffectSpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(PrimaryAttributes, 1.f, EffectContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*PrimaryEffectSpecHandle.Data.Get());

	FGameplayEffectSpecHandle SecondaryEffectSpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(SecondaryAttributes, 1.f, EffectContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SecondaryEffectSpecHandle.Data.Get());
	
	FGameplayEffectSpecHandle VitalEffectSpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(VitalAttributes, 1.f, EffectContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*VitalEffectSpecHandle.Data.Get());

	// 回蓝 GE：PlayerState 的 ASC 跨重生保留，用 Tag 做幂等，避免重复应用导致回蓝翻倍
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (ASC && ManaRegenEffect && HasAuthority()
		&& !ASC->HasMatchingGameplayTag(GASGameplayTags::State_Regen_Mana))
	{
		FGameplayEffectContextHandle RegenContext = ASC->MakeEffectContext();
		RegenContext.AddSourceObject(this);
		ASC->ApplyGameplayEffectToSelf(ManaRegenEffect.GetDefaultObject(), 1.f, RegenContext);
	}
}

void AGASCharacterBase::RecalculateAttributes()
{
	if (!HasAuthority())
	{
		return;
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC || !SecondaryAttributes)
	{
		return;
	}

	// 移除旧的一次性/无限 GE，重新应用以触发 MMC 重算
	ASC->RemoveActiveGameplayEffectBySourceEffect(SecondaryAttributes, nullptr);

	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(SecondaryAttributes, 1.f, Context);
	if (Spec.IsValid())
	{
		ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}

	if (UGASAttributeSet* GASAS = const_cast<UGASAttributeSet*>(ASC->GetSet<UGASAttributeSet>()))
	{
		GASAS->SetHealth(FMath::Min(GASAS->GetHealth(), GASAS->GetMaxHealth()));
		GASAS->SetMana(FMath::Min(GASAS->GetMana(), GASAS->GetMaxMana()));
	}
}

void AGASCharacterBase::AddCharacterAbilities()
{
	UGASAbilitySystemComponent* GASASC = Cast<UGASAbilitySystemComponent>(GetAbilitySystemComponent());
	if (!HasAuthority() || !GASASC) return;
	GASASC->AddCharacterAbility(AbilityLists);
}

void AGASCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AGASCharacterBase, bDead);
}

void AGASCharacterBase::BindAttributeDelegates()
{
	if (bDelegatesBound) return;

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC) return;

	UGASAttributeSet* GASAS = const_cast<UGASAttributeSet*>(ASC->GetSet<UGASAttributeSet>());
	if (!GASAS)
	{
		GASAS = Cast<UGASAttributeSet>(GetAttributeSet());
	}
	if (!GASAS) return;

	GASAS->OnOutOfHealth.AddUObject(this, &AGASCharacterBase::HandleOutOfHealth);
	GASAS->OnDamaged.AddUObject(this, &AGASCharacterBase::HandleDamaged);

	bDelegatesBound = true;
}

void AGASCharacterBase::HandleOutOfHealth(const FEffectProperties& Props)
{
	if (bDead) return;

	AActor* Killer = Props.SourceAvatarActor ? Props.SourceAvatarActor : Props.SourceCharacter;
	Die(Killer);
}

void AGASCharacterBase::HandleDamaged(const FEffectProperties& Props)
{
	if (bDead || !bUseHitReact) return;
	if (!HasAuthority()) return;

	// 冷却由服务器统一判定，避免每个客户端各算一套
	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	const float Cooldown = HitReactData ? HitReactData->Cooldown : HitReactCooldown;
	if (Now - LastHitReactTime < Cooldown) return;
	LastHitReactTime = Now;

	//通过点积，计算受击方向（这里是通过比较两个点积，在X、Y轴的投影长度实现的）
	EHitReactDirection Direction = EHitReactDirection::Front;
	AActor* Attacker = Props.SourceAvatarActor ? Props.SourceAvatarActor : Props.SourceCharacter;
	if (Attacker)
	{
		const FVector ToAttacker = (Attacker->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
		const float ForwardDot = FVector::DotProduct(GetActorForwardVector(), ToAttacker);
		const float RightDot = FVector::DotProduct(GetActorRightVector(), ToAttacker);

		if (FMath::Abs(ForwardDot) >= FMath::Abs(RightDot))
		{
			Direction = ForwardDot >= 0.f ? EHitReactDirection::Front : EHitReactDirection::Back;
		}
		else
		{
			Direction = RightDot >= 0.f ? EHitReactDirection::Right : EHitReactDirection::Left;
		}
	}

	Multicast_PlayHitReact(static_cast<uint8>(Direction));
}

void AGASCharacterBase::Multicast_PlayHitReact_Implementation(uint8 DirectionIndex)
{
	if (bDead || !bUseHitReact) return;

	UAnimMontage* Montage = nullptr;
	if (HitReactData)
	{
		Montage = HitReactData->GetMontage(static_cast<EHitReactDirection>(DirectionIndex));
	}
	if (!Montage) return;

	StopAnimMontage();
	PlayAnimMontage(Montage);

}

void AGASCharacterBase::Die(AActor* Killer)
{
	if (bDead) return;
	if (!HasAuthority()) return;

	bDead = true;

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->CancelAllAbilities();
	}

	StopAnimMontage();
	if (DeathMontage)
	{
		PlayAnimMontage(DeathMontage);
	}

	SetCanBeDamaged(false);

	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->DisableMovement();
	}

	//UE蓝图中待操作
	OnDeath.Broadcast(Killer);

	if (AGASGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AGASGameMode>() : nullptr)
	{
		GM->OnCharacterDied(this, Killer);
	}
}

void AGASCharacterBase::OnRep_Dead()
{
	if (!bDead) return;

	// 客户端预测的能力可能还在 Active（服务器已取消，但客户端没收到 EndAbility）
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->CancelAllAbilities();
	}

	StopAnimMontage();
	if (DeathMontage)
	{
		PlayAnimMontage(DeathMontage);
	}

	SetCanBeDamaged(false);

	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->DisableMovement();
	}

	OnDeathVisuals();
}

void AGASCharacterBase::OnDeathVisuals()
{
}

bool AGASCharacterBase::IsDead() const
{
	return bDead;
}


void AGASCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	//重生时保证相应标签移除
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		if (ASC->HasMatchingGameplayTag(GASGameplayTags::State_Attacking))
		{
			ASC->SetLooseGameplayTagCount(GASGameplayTags::State_Attacking, 0);
		}
	}

}


void AGASCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

FGenericTeamId AGASCharacterBase::GetGenericTeamId() const
{
	return TeamId;
}

void AGASCharacterBase::Multicast_OnHitFeedback_Implementation(AActor* Victim, FVector_NetQuantize Location, float Damage, bool bCrit)
{
	APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	AGASHUD* HUD = PC ? Cast<AGASHUD>(PC->GetHUD()) : nullptr;
	if (HUD)
	{
		HUD->ShowCombatFeedback(Location, Damage, bCrit, this, Victim);
	}
}

void AGASCharacterBase::ApplyLocalHitstop(float Duration, float Dilation)
{
	if (Duration <= 0.f || !GetWorld() || HitstopTimer.IsValid())
	{
		return;
	}

	//CustomTimerDilation局部时间膨胀，只控制当前的Actor
	const float OriginalDilation = CustomTimeDilation;
	CustomTimeDilation = FMath::Max(0.01f, Dilation);

	//设置一个定时器回调（Timer Callback），在定时器结束时恢复角色的时间膨胀
	FTimerDelegate Delegate = FTimerDelegate::CreateWeakLambda(this, [this, OriginalDilation]()
	{
		CustomTimeDilation = OriginalDilation;
	});
	GetWorldTimerManager().SetTimer(HitstopTimer, Delegate, Duration, false);
}
