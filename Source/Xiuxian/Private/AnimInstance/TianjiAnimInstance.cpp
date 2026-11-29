// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/TianjiAnimInstance.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"

#include"Character/Tianji.h"
#include "Component/Combat.h"

void UTianjiAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	MyCharacter = Cast<ATianji>(TryGetPawnOwner());

	if (!MyCharacter.IsValid())
	{
		return;
	}
	MyCharacterMovement = MyCharacter->GetCharacterMovement();
	Combat = MyCharacter->FindComponentByClass<UCombat>();


}

void UTianjiAnimInstance::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);

	if (!MyCharacterMovement.IsValid())
	{
		return;
	}
	Velocity = MyCharacterMovement->Velocity;
	GroundSpeed = UKismetMathLibrary::VSizeXY(Velocity);
	IsFalling = MyCharacterMovement->IsFalling();
	WeaponState = MyCharacter->GetWeaponState();
	
	if (!Combat.IsValid())
	{
		return;
	}
	DeathPose = Combat->GetDeathPose();
}
