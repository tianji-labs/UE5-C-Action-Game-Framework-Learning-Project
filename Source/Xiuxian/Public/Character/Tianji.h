// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "StateType.h"
#include "Interface/GetHitInterface.h"

#include "Tianji.generated.h"

class UInputAction;
struct FInputActionValue;
class UCharacterMovementComponent;
class USpringArmComponent;
class UCameraComponent;
class AWeapon;
class UCombat;
class UAttributeComponent;
class UEnhancedInputComponent;


UCLASS()
class XIUXIAN_API ATianji : public ACharacter, public IGetHitInterface
{
	GENERATED_BODY()

public:
	ATianji();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//UE的FORCEINLINE强制内联
	FORCEINLINE void SetOverlappingItem(AActor* Item) { OverlappingItem = Item; }

	FORCEINLINE EWeaponState GetWeaponState() const { return WeaponState; }

	FORCEINLINE TObjectPtr<AWeapon> GetEquippedWeapon() const { return EquippedWeapon; }

protected:
	virtual void BeginPlay() override;

private:
	//视角移动
	void Look(const FInputActionValue& Value);
	void Move(const FInputActionValue& Value);
	//停止移动后调回walkspeed
	void Release(const FInputActionValue& Value);
	//按键shift加速
	void Sprint();
	void Jump();
	//拾取对象若为武器则调用PickupWeapon
	void Pickup();
	void PickupWeapon(AWeapon* Weapon);
	void Attack();
	//响应武器的ExecuteGetHit
	void GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter);

	

	UPROPERTY(EditAnywhere, Category = "Person | MovementComponent")
	TObjectPtr<UCharacterMovementComponent> MovementComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Person | CombatComponent")
	TObjectPtr<UCombat> Combat;

	UPROPERTY(EditDefaultsOnly, Category = "Person | AttributeComponent")
	TObjectPtr<UAttributeComponent> AttributeComponent; 

	UPROPERTY(VisibleAnywhere, Category = "Person | Camera")
	TObjectPtr<USpringArmComponent> SpringArm;
	UPROPERTY(VisibleAnywhere, Category = "Person | Camera")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(VisibleAnywhere, Category = "Person | Input")
	TObjectPtr<UEnhancedInputComponent> EnhancedInputComponent;
	UPROPERTY(EditDefaultsOnly,Category = "Person | Input")
	TObjectPtr<UInputAction> IA_Look;
	UPROPERTY(EditDefaultsOnly,Category = "Person | Input")
	TObjectPtr<UInputAction> IA_Move;
	UPROPERTY(EditDefaultsOnly,Category = "Person | Input")
	TObjectPtr<UInputAction> IA_Sprint;
	UPROPERTY(EditDefaultsOnly,Category = "Person | Input")
	TObjectPtr<UInputAction> IA_Jump;
	UPROPERTY(EditDefaultsOnly, Category = "Person | Input")
	TObjectPtr<UInputAction> IA_Pickup;
	UPROPERTY(EditDefaultsOnly, Category = "Person | Input")
	TObjectPtr<UInputAction> IA_Attack;

	UPROPERTY(EditAnywhere, Category = "Person | Sound")
	TObjectPtr<USoundBase> GetHitSound;

	UPROPERTY(VisibleAnywhere, Category = "Person | Information")
	TWeakObjectPtr<AActor> OverlappingItem;

	UPROPERTY(VisibleAnywhere, Category = "Person | Information")
	TObjectPtr<AWeapon> EquippedWeapon = nullptr;
	UPROPERTY(EditAnywhere, Category = "Person | Move")
	float WalkSpeed = 400.f;
	UPROPERTY(EditAnywhere, Category = "Person | Move")
	float RunSpeed = 600.f;

	EWeaponState WeaponState = EWeaponState::EWS_Unequipped;

	

};
