// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "HitReactDataAsset.generated.h"

class UAnimMontage;

UENUM(BlueprintType)
enum class EHitReactDirection : uint8
{
	Front	UMETA(DisplayName = "Front"),
	Back	UMETA(DisplayName = "Back"),
	Left	UMETA(DisplayName = "Left"),
	Right	UMETA(DisplayName = "Right")
};

/**
 * 四方向受击蒙太奇配置。没有对应方向时回退到 Fallback。
 */
UCLASS()
class GASCOMBAT_API UHitReactDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> Front;

	UPROPERTY(EditDefaultsOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> Back;

	UPROPERTY(EditDefaultsOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> Left;

	UPROPERTY(EditDefaultsOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> Right;

	UPROPERTY(EditDefaultsOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> Fallback;

	UPROPERTY(EditDefaultsOnly, Category = "HitReact")
	float Cooldown = 0.25f;

	UAnimMontage* GetMontage(EHitReactDirection Direction) const;
};
