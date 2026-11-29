// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/HitReactDataAsset.h"
#include "Animation/AnimMontage.h"

UAnimMontage* UHitReactDataAsset::GetMontage(EHitReactDirection Direction) const
{
	switch (Direction)
	{
	case EHitReactDirection::Front:
		return Front ? Front : Fallback;
	case EHitReactDirection::Back:
		return Back ? Back : Fallback;
	case EHitReactDirection::Left:
		return Left ? Left : Fallback;
	case EHitReactDirection::Right:
		return Right ? Right : Fallback;
	default:
		return Fallback;
	}
}
