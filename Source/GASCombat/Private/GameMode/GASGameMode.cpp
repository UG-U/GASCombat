// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMode/GASGameMode.h"
#include "Character/GASCharacterBase.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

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
	if (!Victim)
	{
		return;
	}

	// 敌人（无 Controller）死亡：以后在这里发经验
	if (Victim->GetController() == nullptr)
	{
		UE_LOG(LogTemp, Log, TEXT("[GASGameMode] 敌人 %s 被 %s 击杀"), *Victim->GetName(), *GetNameSafe(Killer));
	}
}
