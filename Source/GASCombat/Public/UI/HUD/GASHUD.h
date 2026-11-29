// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TimerManager.h"
#include "GASHUD.generated.h"



class APlayerState;
class APlayerController;
class UAbilitySystemComponent;
class UAttributeSet;
class UOverlayWidgetController;
class UGASUserWidget;
class UGASOverlayWidgetController;
class UCombatFeedbackDataAsset;
class UDamageNumberWidget;
class UMenuAttributeWidgetController;
struct FWidgetControllerParams;
/**
 * 
 */
UCLASS()
class GASCOMBAT_API AGASHUD : public AHUD
{
	GENERATED_BODY()
	
public:

	void InitOverlay(APlayerState* PS, APlayerController* PC, UAbilitySystemComponent* ASC, UAttributeSet* AS);
	UGASOverlayWidgetController* GetGASOverlayWidgetController(const FWidgetControllerParams& WCParams);
	UMenuAttributeWidgetController* GetMenuAttributeWidgetController(const FWidgetControllerParams& WCParams);
	UPROPERTY()
	TObjectPtr<UGASUserWidget>OverlayWidget;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UGASUserWidget>OverlayWidgetClass;
	UPROPERTY()
	TObjectPtr<UGASOverlayWidgetController>OverlayWidgetController;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UGASOverlayWidgetController>OverlayWidgetControllerClass;

	UPROPERTY()
	TObjectPtr<UMenuAttributeWidgetController>MenuAttributeWidgetController;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UMenuAttributeWidgetController>MenuAttributeWidgetControllerClass;

public:
	void ShowCombatFeedback(const FVector& Location, float Damage, bool bCrit, AActor* Attacker, AActor* Victim);
	void ShowDamageNumber(const FVector& Location, float Damage, bool bCrit, const FLinearColor& Color);

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Feedback")
	TObjectPtr<UCombatFeedbackDataAsset> CombatFeedbackData;

protected:
	UPROPERTY()
	TArray<TObjectPtr<UDamageNumberWidget>> DamageNumberPool;

	TMap<UDamageNumberWidget*, FTimerHandle> DamageNumberTimers;

	int32 DamageNumberCursor = 0;
	int32 MaxDamageNumbers = 16;
};
