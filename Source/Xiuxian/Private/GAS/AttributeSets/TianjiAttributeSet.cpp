// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AttributeSets/TianjiAttributeSet.h"

#include "GameplayEffectExtension.h"

UTianjiAttributeSet::UTianjiAttributeSet()
{
	// 初始化基础值与当前值
	InitHealth(100.f);
	InitMaxHealth(100.f);
	InitAttackPower(10.f);
	InitDefense(5.f);
}

void UTianjiAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute,float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	ClampAttribute(Attribute, NewValue);
}

void UTianjiAttributeSet::PreAttributeBaseChange(const FGameplayAttribute& Attribute,float& NewValue) const
{
	Super::PreAttributeBaseChange(Attribute, NewValue);

	ClampAttribute(Attribute, NewValue);
}

bool UTianjiAttributeSet::PreGameplayEffectExecute(FGameplayEffectModCallbackData& Data)
{
	Super::PreGameplayEffectExecute(Data);
	UE_LOG(LogTemp, Warning, TEXT("Before GE"));
	return true;
}

void UTianjiAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	UE_LOG(LogTemp, Warning, TEXT("After GE"));

}

void UTianjiAttributeSet::ClampAttribute(const FGameplayAttribute& Attribute,float& NewValue) const
{
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
}