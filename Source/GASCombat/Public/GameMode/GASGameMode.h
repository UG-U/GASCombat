// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TimerManager.h"
#include "GASGameMode.generated.h"

class AGASCharacterBase;

/**
 * 全局规则：玩家重生、死亡通知。
 */
UCLASS()
class GASCOMBAT_API AGASGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	// 由 PlayerController 在玩家死亡时调用
	UFUNCTION(BlueprintCallable, Category = "Respawn")
	void RequestRespawn(AController* Controller);

	// 死亡统一入口（敌人以后在这里发经验）
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void OnCharacterDied(AGASCharacterBase* Victim, AActor* Killer);

protected:
	void RespawnPlayer(AController* Controller);

	// 重生延迟，可在 BP_GameMode 里调
	UPROPERTY(EditDefaultsOnly, Category = "Respawn")
	float RespawnDelay = 3.f;

	// 防止同一控制器重复排队
	TMap<TWeakObjectPtr<AController>, FTimerHandle> RespawnTimers;
};
