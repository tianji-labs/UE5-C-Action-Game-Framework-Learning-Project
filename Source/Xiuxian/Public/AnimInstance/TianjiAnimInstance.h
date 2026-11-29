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

	UPROPERTY(BlueprintReadOnly, Category = "Person | Movement")
	TWeakObjectPtr<UCharacterMovementComponent> MyCharacterMovement;  

	UPROPERTY(BlueprintReadOnly, Category = "Person | Movement")
	bool IsFalling;

	UPROPERTY(BlueprintReadOnly, Category = "Person | Movement")
	FVector Velocity;

	UPROPERTY(BlueprintReadOnly, Category = "Person | Movement")
	float GroundSpeed;
	UPROPERTY(BlueprintReadOnly, Category = "Person | StateType")
	EWeaponState WeaponState;

	UPROPERTY(BlueprintReadOnly, Category = "Person | StateType")
	EDeathPose DeathPose;

	TWeakObjectPtr<UCombat> Combat;
};
