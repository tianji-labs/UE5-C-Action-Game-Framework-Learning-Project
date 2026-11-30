// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include"Character/StateType.h"
#include "TianjiAnimInstance.generated.h"


class ATianji;
class UCharacterMovementComponent;
class UCombat;

UCLASS()
class XIUXIAN_API UTianjiAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
protected:

	virtual void NativeInitializeAnimation() override;

	virtual void NativeUpdateAnimation(float DeltaTime) override;

	UPROPERTY(BlueprintReadOnly)
	TWeakObjectPtr<ATianji> MyCharacter; 

	UPROPERTY(BlueprintReadOnly, Category = "Personal | Movement")
	TWeakObjectPtr<UCharacterMovementComponent> MyCharacterMovement;  

	UPROPERTY(BlueprintReadOnly, Category = "Personal | Movement")
	bool IsFalling;

	UPROPERTY(BlueprintReadOnly, Category = "Personal | Movement")
	FVector Velocity;

	UPROPERTY(BlueprintReadOnly, Category = "Personal | Movement")
	float GroundSpeed;
	UPROPERTY(BlueprintReadOnly, Category = "Personal | StateType")
	EWeaponState WeaponState;

	UPROPERTY(BlueprintReadOnly, Category = "Personal | StateType")
	EDeathPose DeathPose;

	TWeakObjectPtr<UCombat> Combat;
};
