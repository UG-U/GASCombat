// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CombatInterface.generated.h"

class AActor;

UINTERFACE(MinimalAPI)
class UCombatInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class GASCOMBAT_API ICombatInterface
{
	GENERATED_BODY()


public:
	//获取角色等级
	virtual int32 GetPlayerLevel();

	// 死亡入口：由伤害结算方在服务器调用
	virtual void Die(AActor* Killer);

	// 是否已死亡
	virtual bool IsDead() const;
};
