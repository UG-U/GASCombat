// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayAbility/GASGameplayAbility.h"
#include "Interface/CombatInterface.h"

UGASGameplayAbility::UGASGameplayAbility()
{
	// 死亡阻塞改由 CanActivateAbility 中的 IsDead() 判断：
	// 不再把 State.Dead 写进 ActivationBlockedTags，避免客户端残留标签把能力永久挡住。
}

bool UGASGameplayAbility::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags,
	FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	const AActor* Avatar = ActorInfo ? ActorInfo->AvatarActor.Get() : nullptr;
	if (const ICombatInterface* CombatAvatar = Cast<ICombatInterface>(Avatar))
	{
		return !CombatAvatar->IsDead();
	}

	return true;
}
