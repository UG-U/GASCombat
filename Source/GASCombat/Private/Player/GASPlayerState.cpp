// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/GASPlayerState.h"
#include <AbilitySystem/GASAbilitySystemComponent.h>
#include <AbilitySystem/GASAttributeSet.h>
#include <Net/UnrealNetwork.h>
#include "GASGameplayTags.h"
#include "Character/GASCharacterBase.h"
#include "DataAsset/ProgressionDataAsset.h"
#include "GASGameplayTags.h"

AGASPlayerState::AGASPlayerState()
{
	NetUpdateFrequency = 100.f;

	//初始化AbilitySystemComponent
	AbilitySystemComponent = CreateDefaultSubobject<UGASAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);//设置AbilitySystemComponent为可复制
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);//设置AbilitySystemComponent的复制模式为混合模式
	
	AttributeSet = CreateDefaultSubobject<UGASAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* AGASPlayerState::GetAbilitySystemComponent()const
{
    return AbilitySystemComponent;
}

void AGASPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AGASPlayerState, Level);
	DOREPLIFETIME(AGASPlayerState, Experience);
	DOREPLIFETIME(AGASPlayerState, AttributePoints);
	DOREPLIFETIME(AGASPlayerState, XPToNextCache);
}



void AGASPlayerState::OnRep_Level(int32 OldLevel)
{
	OnLevelChanged.Broadcast(Level);
	OnExperienceChanged.Broadcast(Experience, GetXPToNextLevel());
}

void AGASPlayerState::OnRep_Experience()
{
	OnExperienceChanged.Broadcast(Experience, GetXPToNextLevel());
}

void AGASPlayerState::OnRep_AttributePoints()
{
	OnAttributePointsChanged.Broadcast(AttributePoints);
}

void AGASPlayerState::OnRep_XPToNextCache()
{
	OnExperienceChanged.Broadcast(Experience, XPToNextCache);
}

void AGASPlayerState::SetProgressionData(UProgressionDataAsset* InData)
{
	ProgressionData = InData;
	XPToNextCache = GetXPToNextLevel();
}

float AGASPlayerState::GetXPToNextLevel() const
{
	if (!HasAuthority())
	{
		return XPToNextCache;
	}

	if (ProgressionData)
	{
		return ProgressionData->GetXPToNext(Level);
	}

	const int32 MaxLevel = 10;
	if (Level >= MaxLevel)
	{
		return 0.f;
	}
	return FMath::RoundToFloat(100.f * FMath::Pow(static_cast<float>(Level), 1.3f) / 10.f) * 10.f;
}

void AGASPlayerState::AddExperience(float Amount, FGameplayTag Source)
{
	if (!HasAuthority() || Amount <= 0.f)
	{
		return;
	}

	const int32 MaxLevel = ProgressionData ? ProgressionData->MaxLevel : 10;
	const int32 PointsPerLevel = ProgressionData ? ProgressionData->PointsPerLevel : 3;

	Experience += Amount;
	int32 LevelsGained = 0;

	while (Level < MaxLevel && Experience >= GetXPToNextLevel())
	{
		Experience -= GetXPToNextLevel();
		++Level;
		AttributePoints += PointsPerLevel;
		++LevelsGained;
	}

	if (Level >= MaxLevel)
	{
		Experience = 0.f;
	}

	XPToNextCache = GetXPToNextLevel();

	OnExperienceChanged.Broadcast(Experience, XPToNextCache);
	OnLevelChanged.Broadcast(Level);
	OnAttributePointsChanged.Broadcast(AttributePoints);

	if (LevelsGained > 0)
	{
		if (AGASCharacterBase* Character = Cast<AGASCharacterBase>(GetPawn()))
		{
			Character->RecalculateAttributes();
		}
		if (AbilitySystemComponent)
		{
			AbilitySystemComponent->ExecuteGameplayCue(GASGameplayTags::GameplayCue_LevelUp);
		}
	}
}

bool AGASPlayerState::TrySpendAttributePoint(FGameplayTag AttributeTag)
{
	if (!HasAuthority() || AttributePoints <= 0 || !ProgressionData)
	{
		return false;
	}

	const FAttributeUpgradeEntry* Entry = ProgressionData->FindAttributeEntry(AttributeTag);
	if (!Entry || !Entry->Attribute.IsValid() || !AbilitySystemComponent)
	{
		return false;
	}

	const float CurrentValue = AbilitySystemComponent->GetNumericAttribute(Entry->Attribute);
	if (Entry->MaxPoints > 0.f && CurrentValue >= Entry->MaxPoints)
	{
		return false;
	}

	AbilitySystemComponent->SetNumericAttributeBase(Entry->Attribute, CurrentValue + 1.f);
	--AttributePoints;

	OnAttributePointsChanged.Broadcast(AttributePoints);

	if (AGASCharacterBase* Character = Cast<AGASCharacterBase>(GetPawn()))
	{
		Character->RecalculateAttributes();
	}

	return true;
}
