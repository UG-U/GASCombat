// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/GASHUD.h"
#include "DataAsset/CombatFeedbackDataAsset.h"
#include "Widget/DamageNumberWidget.h"
#include "Character/GASCharacterBase.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include"Widget/GASUserWidget.h"
#include"Widget/WidgetController/GASOverlayWidgetController.h"
#include"Widget/WidgetController/MenuAttributeWidgetController.h"
void AGASHUD::InitOverlay(APlayerState* PS, APlayerController* PC, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	check(OverlayWidgetClass);
	check(OverlayWidgetControllerClass);
	check(MenuAttributeWidgetControllerClass);

	// 重生时复用已有 Overlay，避免 HUD 叠加
	if (OverlayWidget)
	{
		const FWidgetControllerParams ExistingParams(PS, PC, ASC, AS);
		if (UGASOverlayWidgetController* ExistingController = GetGASOverlayWidgetController(ExistingParams))
		{
			ExistingController->BroadcastInitialValue();
		}
		return;
	}
	UGASUserWidget* Widget = CreateWidget<UGASUserWidget>(GetWorld(), OverlayWidgetClass);
	OverlayWidget = Cast<UGASUserWidget>(Widget);
	const FWidgetControllerParams WCParams(PS, PC, ASC, AS);
	UGASOverlayWidgetController* OverlayController = GetGASOverlayWidgetController(WCParams);
	UMenuAttributeWidgetController* MenuController = GetMenuAttributeWidgetController(WCParams);
	OverlayWidget->SetWidgetController(OverlayController);
	OverlayController->BroadcastInitialValue();
	Widget->AddToViewport();
}

UGASOverlayWidgetController* AGASHUD::GetGASOverlayWidgetController(const FWidgetControllerParams& WCParams)
{
	if (OverlayWidgetController == nullptr)
	{
		OverlayWidgetController = NewObject<UGASOverlayWidgetController>(this, OverlayWidgetControllerClass);
		OverlayWidgetController->SetWidgetControllerParams(WCParams);
		OverlayWidgetController->BindCallbacksToDependencies();
		return OverlayWidgetController;
	}
	return OverlayWidgetController;
}

UMenuAttributeWidgetController* AGASHUD::GetMenuAttributeWidgetController(const FWidgetControllerParams& WCParams)
{
	if (MenuAttributeWidgetController == nullptr)
	{
		MenuAttributeWidgetController = NewObject<UMenuAttributeWidgetController>(this, MenuAttributeWidgetControllerClass);
		MenuAttributeWidgetController->SetWidgetControllerParams(WCParams);
		MenuAttributeWidgetController->BindCallbacksToDependencies();
		return MenuAttributeWidgetController;
	}
	return MenuAttributeWidgetController;
}

void AGASHUD::ShowCombatFeedback(const FVector& Location, float Damage, bool bCrit, AActor* Attacker, AActor* Victim)
{
	if (!CombatFeedbackData)
	{
		return;
	}

	if (CombatFeedbackData->HitVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			this, CombatFeedbackData->HitVFX, Location, FRotator::ZeroRotator, FVector(1.f), true);
	}

	if (CombatFeedbackData->HitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, CombatFeedbackData->HitSound, Location);
	}

	const FLinearColor Color = bCrit ? CombatFeedbackData->CritColor : CombatFeedbackData->NormalColor;
	ShowDamageNumber(Location + FVector(0.f, 0.f, 80.f), Damage, bCrit, Color);

	// 只有本地玩家是攻击者或受击者时才顿帧
	APlayerController* PC = GetOwningPlayerController();
	APawn* MyPawn = PC ? PC->GetPawn() : nullptr;
	if (MyPawn && (MyPawn == Attacker || MyPawn == Victim))
	{
		if (AGASCharacterBase* Character = Cast<AGASCharacterBase>(MyPawn))
		{
			Character->ApplyLocalHitstop(CombatFeedbackData->HitstopDuration, CombatFeedbackData->HitstopDilation);
		}
	}
}

void AGASHUD::ShowDamageNumber(const FVector& Location, float Damage, bool bCrit, const FLinearColor& Color)
{
	if (!CombatFeedbackData || !CombatFeedbackData->DamageNumberClass)
	{
		return;
	}

	APlayerController* PC = GetOwningPlayerController();
	if (!PC)
	{
		return;
	}

	FVector2D ScreenPosition;
	if (!UGameplayStatics::ProjectWorldToScreen(PC, Location, ScreenPosition))
	{
		return;
	}

	UDamageNumberWidget* Widget = nullptr;
	for (UDamageNumberWidget* Candidate : DamageNumberPool)
	{
		if (Candidate && Candidate->GetVisibility() == ESlateVisibility::Collapsed)
		{
			Widget = Candidate;
			break;
		}
	}

	if (!Widget)
	{
		if (DamageNumberPool.Num() >= MaxDamageNumbers)
		{
			Widget = DamageNumberPool[DamageNumberCursor];
			DamageNumberCursor = (DamageNumberCursor + 1) % DamageNumberPool.Num();
		}
		else
		{
			Widget = CreateWidget<UDamageNumberWidget>(PC, CombatFeedbackData->DamageNumberClass);
			if (!Widget)
			{
				return;
			}
			DamageNumberPool.Add(Widget);
			Widget->AddToViewport(0);
		}
	}

	Widget->SetVisibility(ESlateVisibility::HitTestInvisible);
	Widget->SetPositionInViewport(ScreenPosition, false);
	Widget->PlayDamageNumber(Damage, bCrit, Color);

	FTimerHandle& Handle = DamageNumberTimers.FindOrAdd(Widget);
	GetWorldTimerManager().ClearTimer(Handle);
	GetWorldTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(this, [Widget]()
	{
		if (Widget)
		{
			Widget->SetVisibility(ESlateVisibility::Collapsed);
		}
	}), CombatFeedbackData->DamageNumberLife, false);
}
