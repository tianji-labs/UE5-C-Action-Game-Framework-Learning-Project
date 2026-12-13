// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "TianjiAttributeSet.generated.h"

// GAS 属性访问器宏
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class XIUXIAN_API UTianjiAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	UTianjiAttributeSet();

	UPROPERTY(VisibleAnywhere, Category = "GAS|Attributes")
	FGameplayAttributeData Health;

	UPROPERTY(VisibleAnywhere, Category = "GAS|Attributes")
	FGameplayAttributeData MaxHealth;

	UPROPERTY(VisibleAnywhere, Category = "GAS|Attributes")
	FGameplayAttributeData AttackPower;

	UPROPERTY(VisibleAnywhere, Category = "GAS|Attributes")
	FGameplayAttributeData Defense;

	ATTRIBUTE_ACCESSORS(UTianjiAttributeSet, Health)
	ATTRIBUTE_ACCESSORS(UTianjiAttributeSet, MaxHealth)
	ATTRIBUTE_ACCESSORS(UTianjiAttributeSet, AttackPower)
	ATTRIBUTE_ACCESSORS(UTianjiAttributeSet, Defense)

protected:
	//限制属性最终当前值的变化
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute,float& NewValue) override;
	//限制属性基础值的变化
	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute,float& NewValue) const override;

	virtual bool PreGameplayEffectExecute(FGameplayEffectModCallbackData& Data) override;

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

private:
	void ClampAttribute(const FGameplayAttribute& Attribute,float& NewValue) const;




};
