// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMode/GASGameMode.h"
#include "Character/GASEnemy.h"
#include "Character/GASCharacter.h"
#include "Player/GASPlayerState.h"
#include "DataAsset/ProgressionDataAsset.h"
#include "GameplayEffect/EnemyRewardComponent.h"
#include "Character/GASCharacterBase.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

void AGASGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (NewPlayer)
	{
		if (AGASPlayerState* PS = NewPlayer->GetPlayerState<AGASPlayerState>())
		{
			PS->SetProgressionData(ProgressionData);
		}
	}
}

void AGASGameMode::RequestRespawn(AController* Controller)
{
	if (!Controller)
	{
		return;
	}

	const TWeakObjectPtr<AController> Key(Controller);
	if (RespawnTimers.Contains(Key))
	{
		return;
	}

	FTimerHandle& Handle = RespawnTimers.Add(Key);
	FTimerDelegate Delegate = FTimerDelegate::CreateUObject(this, &AGASGameMode::RespawnPlayer, Controller);
	GetWorldTimerManager().SetTimer(Handle, Delegate, RespawnDelay, false);
}

void AGASGameMode::RespawnPlayer(AController* Controller)
{
	RespawnTimers.Remove(TWeakObjectPtr<AController>(Controller));

	APlayerController* PC = Cast<APlayerController>(Controller);
	if (!PC || !IsValid(PC))
	{
		return;
	}

	// 清理旧尸体，避免场景里堆叠
	if (APawn* DeadPawn = PC->GetPawn())
	{
		DeadPawn->Destroy();
	}

	RestartPlayer(PC);
	if (PC->GetPawn() == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("[GASGameMode] RestartPlayer 失败：请检查地图是否有 PlayerStart"));
	}
}

void AGASGameMode::OnCharacterDied(AGASCharacterBase* Victim, AActor* Killer)
{
	if (!Victim || !Victim->HasAuthority())
	{
		return;
	}

	AGASEnemy* Enemy = Cast<AGASEnemy>(Victim);
	if (!Enemy)
	{
		return;
	}

	AGASCharacter* KillerCharacter = Cast<AGASCharacter>(Killer);
	AGASPlayerState* KillerState = KillerCharacter ? KillerCharacter->GetPlayerState<AGASPlayerState>() : nullptr;
	if (!KillerState)
	{
		return;
	}

	UEnemyRewardComponent* Reward = Enemy->FindComponentByClass<UEnemyRewardComponent>();
	if (Reward && Reward->IsXPAwarded())
	{
		return;
	}

	const int32 EnemyLevel = Reward ? FMath::Max(1, Reward->Level) : FMath::Max(1, Enemy->Level);
	const float XP = Reward
		? Reward->GetXPReward(ProgressionData)
		: (ProgressionData
			? ProgressionData->GetXPReward(FGameplayTag(), EnemyLevel)
			: FMath::RoundToFloat(20.f * FMath::Pow(static_cast<float>(EnemyLevel), 1.2f)));

	if (Reward)
	{
		Reward->MarkXPAwarded();
	}

	KillerState->AddExperience(XP, FGameplayTag());

	UE_LOG(LogTemp, Log, TEXT("[XP] %s 击杀 Lv%d 敌人，获得 %.0f 经验"),
		*KillerState->GetPlayerName(), EnemyLevel, XP);
}
