// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CombatFeedbackDataAsset.generated.h"

class UNiagaraSystem;
class USoundBase;
class UUserWidget;

/**
 * 命中反馈配置：特效、音效、飘字、顿帧。
 */
UCLASS()
class GASCOMBAT_API UCombatFeedbackDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Hit")
	TObjectPtr<UNiagaraSystem> HitVFX;

	UPROPERTY(EditDefaultsOnly, Category = "Hit")
	TObjectPtr<USoundBase> HitSound;

	UPROPERTY(EditDefaultsOnly, Category = "Hit")
	TSubclassOf<UUserWidget> DamageNumberClass;

	// 顿帧时长（秒）
	UPROPERTY(EditDefaultsOnly, Category = "Hit")
	float HitstopDuration = 0.06f;
	//时间膨胀系数，即时间缩放
	UPROPERTY(EditDefaultsOnly, Category = "Hit")
	float HitstopDilation = 0.05f;

	UPROPERTY(EditDefaultsOnly, Category = "Hit")
	float DamageNumberLife = 0.8f;

	UPROPERTY(EditDefaultsOnly, Category = "Hit")
	FLinearColor NormalColor = FLinearColor::White;

	UPROPERTY(EditDefaultsOnly, Category = "Hit")
	FLinearColor CritColor = FLinearColor(1.f, 0.5f, 0.f);
};
