// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widget/WidgetController/GASWidgetController.h"
#include <GameplayEffectTypes.h>
#include "GASOverlayWidgetController.generated.h"


class UGASUserWidget;

USTRUCT(BlueprintType)
struct FUIWidgetRow :public FTableRowBase {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	FGameplayTag MessageTag = FGameplayTag();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText Message = FText();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UGASUserWidget>MessageWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UTexture2D* Image = nullptr;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMessageWidgetRowSignature, FUIWidgetRow, Row);

//属性变化委托声明
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributeChangedSignature, float, NewAttribute);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnXPChangedSignature, float, NewXP, float, XPToNext);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLevelChangedUISignature, int32, NewLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPointsChangedUISignature, int32, NewPoints);

/**
 * 
 */
UCLASS(Blueprintable,BlueprintType)
class GASCOMBAT_API UGASOverlayWidgetController : public UGASWidgetController
{
	GENERATED_BODY()
	
public:

	virtual void BroadcastInitialValue()override;
	virtual void BindCallbacksToDependencies()override;

	UPROPERTY(BlueprintAssignable,Category="GAS|Attributes")
	FOnAttributeChangedSignature OnHealthChanged;


	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxHealthChanged;


	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnManaChanged;


	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxManaChanged;


	UPROPERTY(BlueprintAssignable,Category="GAS|Attributes")
	FMessageWidgetRowSignature MessageWidgetRowDelegate;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Progression")
	FOnXPChangedSignature OnXPChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Progression")
	FOnLevelChangedUISignature OnLevelChanged;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Progression")
	FOnPointsChangedUISignature OnPointsChanged;

	UFUNCTION()
	void HandleExperienceChanged(float NewExperience, float XPToNext);

	UFUNCTION()
	void HandleLevelChanged(int32 NewLevel);

	UFUNCTION()
	void HandlePointsChanged(int32 NewPoints);

	UPROPERTY(EditAnywhere)
	TObjectPtr<UDataTable>MessageWidgetDataTable;

	template<typename T>
	T* GetDataTableRowByTag(TObjectPtr<UDataTable> DataTable, const FGameplayTag& Tag);



};
template<typename T>
T* UGASOverlayWidgetController::GetDataTableRowByTag(TObjectPtr<UDataTable> DataTable, const FGameplayTag& Tag)
{
	return DataTable->FindRow<T>(Tag.GetTagName(), TEXT(""));
}
