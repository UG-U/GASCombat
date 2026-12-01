// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/WidgetController/GASOverlayWidgetController.h"
#include <AbilitySystem/GASAttributeSet.h>
#include <AbilitySystem/GASAbilitySystemComponent.h>
#include "Player/GASPlayerState.h"

void UGASOverlayWidgetController::BroadcastInitialValue()
{
	UGASAttributeSet* GASAttributeSet = Cast<UGASAttributeSet>(AttributeSet);
	OnHealthChanged.Broadcast(GASAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(GASAttributeSet->GetMaxHealth());
	OnManaChanged.Broadcast(GASAttributeSet->GetMana());
	OnMaxManaChanged.Broadcast(GASAttributeSet->GetMaxMana());

	if (AGASPlayerState* PS = Cast<AGASPlayerState>(PlayerState))
	{
		OnXPChanged.Broadcast(PS->Experience, PS->GetXPToNextLevel());
		OnLevelChanged.Broadcast(PS->Level);
		OnPointsChanged.Broadcast(PS->AttributePoints);
	}
}

void UGASOverlayWidgetController::BindCallbacksToDependencies()
{
	UGASAttributeSet* GASAttributeSet = Cast<UGASAttributeSet>(AttributeSet);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		GASAttributeSet->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnHealthChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		GASAttributeSet->GetMaxHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxHealthChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		GASAttributeSet->GetManaAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnManaChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		GASAttributeSet->GetMaxManaAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxManaChanged.Broadcast(Data.NewValue);
			}
		);
	if (AGASPlayerState* PS = Cast<AGASPlayerState>(PlayerState))
	{
		PS->OnExperienceChanged.AddDynamic(this, &UGASOverlayWidgetController::HandleExperienceChanged);
		PS->OnLevelChanged.AddDynamic(this, &UGASOverlayWidgetController::HandleLevelChanged);
		PS->OnAttributePointsChanged.AddDynamic(this, &UGASOverlayWidgetController::HandlePointsChanged);
	}

	Cast<UGASAbilitySystemComponent>(AbilitySystemComponent)->EffectAssetTags.AddLambda(
		[this](const FGameplayTagContainer& AssetTags)
		{
			for (const FGameplayTag& Tag : AssetTags)
			{
				FGameplayTag MessageTag = FGameplayTag::RequestGameplayTag(FName("Message"));
				if (Tag.MatchesTag(MessageTag))
				{
					FUIWidgetRow* Row = GetDataTableRowByTag<FUIWidgetRow>(MessageWidgetDataTable, Tag);
					if (Row)
					{
						MessageWidgetRowDelegate.Broadcast(*Row);
					}
				}
			}
		}
	);
}



void UGASOverlayWidgetController::HandleExperienceChanged(float NewExperience, float XPToNext)
{
	OnXPChanged.Broadcast(NewExperience, XPToNext);
}

void UGASOverlayWidgetController::HandleLevelChanged(int32 NewLevel)
{
	OnLevelChanged.Broadcast(NewLevel);
}

void UGASOverlayWidgetController::HandlePointsChanged(int32 NewPoints)
{
	OnPointsChanged.Broadcast(NewPoints);
}
