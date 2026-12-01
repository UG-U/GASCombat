// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/WidgetController/MenuAttributeWidgetController.h"
#include"AbilitySystem/GASAttributeSet.h"
#include"DataAsset/AttributeInfo.h"
#include "Player/GASPlayerState.h"
#include "Player/GASPlayerController.h"
void UMenuAttributeWidgetController::BroadcastInitialValue()
{
	UGASAttributeSet* AS = Cast<UGASAttributeSet>(AttributeSet);
	check(DAAttributeInfo);
	for (auto& Pair : AS->TagsToAttribute)
	{
		FGASAttributeInfo Info = DAAttributeInfo->FindAttributeInfoForTag(Pair.Key);
		Info.AttributeValue = Pair.Value().GetNumericValue(AS);
		AttributeInfoDelegate.Broadcast(Info);
	}
}

void UMenuAttributeWidgetController::BindCallbacksToDependencies()
{
	UGASAttributeSet* AS = Cast<UGASAttributeSet>(AttributeSet);
	if (AGASPlayerState* PS = Cast<AGASPlayerState>(PlayerState))
	{
		PS->OnAttributePointsChanged.AddDynamic(this, &UMenuAttributeWidgetController::HandlePointsChanged);
		OnAttributePointsChanged.Broadcast(PS->AttributePoints);
	}

	for (auto& Pair : AS->TagsToAttribute)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Value()).AddLambda(
			[this,Pair,AS](const FOnAttributeChangeData&Data)
			{
				FGASAttributeInfo Info = DAAttributeInfo->FindAttributeInfoForTag(Pair.Key);
				Info.AttributeValue = Pair.Value().GetNumericValue(AS);
				AttributeInfoDelegate.Broadcast(Info);
			}
		);
	}
}

void UMenuAttributeWidgetController::SpendAttributePoint(FGameplayTag AttributeTag)
{
	if (AGASPlayerController* PC = Cast<AGASPlayerController>(PlayerController))
	{
		PC->Server_SpendAttributePoint(AttributeTag);
	}
}

int32 UMenuAttributeWidgetController::GetAttributePoints() const
{
	if (const AGASPlayerState* PS = Cast<AGASPlayerState>(PlayerState))
	{
		return PS->AttributePoints;
	}
	return 0;
}

void UMenuAttributeWidgetController::HandlePointsChanged(int32 NewPoints)
{
	OnAttributePointsChanged.Broadcast(NewPoints);
}
