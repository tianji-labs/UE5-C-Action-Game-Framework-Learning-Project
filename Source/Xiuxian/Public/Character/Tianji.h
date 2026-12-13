// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "StateType.h"
#include "Interface/GetHitInterface.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "GAS/Abilities/BasicAttackAbility.h"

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
class UAbilitySystemComponent;
class UTianjiAttributeSet;
struct FGameplayTag;
class UGameplayEffect;
class UGameplayAbility;

UCLASS()
class XIUXIAN_API ATianji : public ACharacter, public IGetHitInterface, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ATianji();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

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
	//拾取到插槽
	void PickupWeapon(AWeapon* Weapon);
	//调用Combat切换攻击状态
	void Attack();
	//响应武器的ExecuteGetHit并调用Combat切换受击状态
	void GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter);
	//测试
	void TestApplyDamageEffect();



	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Personal | GAS", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Personal | GAS", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTianjiAttributeSet> AttributeSet;

	UPROPERTY(VisibleAnywhere, Category = "Personal | GAS")
	FGameplayTag AttackingTag;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | GAS")
	TSubclassOf<UGameplayEffect> TakeDamageEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | GAS| Abilities")
	TSubclassOf<UGameplayAbility> BasicAttackAbilityClass;

	FGameplayAbilitySpecHandle BasicAttackAbilityHandle;

	UPROPERTY(EditAnywhere, Category = "Personal | MovementComponent")
	TObjectPtr<UCharacterMovementComponent> MovementComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | CombatComponent")
	TObjectPtr<UCombat> Combat;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | AttributeComponent")
	TObjectPtr<UAttributeComponent> AttributeComponent; 

	UPROPERTY(VisibleAnywhere, Category = "Personal | Camera")
	TObjectPtr<USpringArmComponent> SpringArm;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Camera")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(VisibleAnywhere, Category = "Personal | Input")
	TObjectPtr<UEnhancedInputComponent> EnhancedInputComponent;
	UPROPERTY(EditDefaultsOnly,Category = "Personal | Input")
	TObjectPtr<UInputAction> IA_Look;
	UPROPERTY(EditDefaultsOnly,Category = "Personal | Input")
	TObjectPtr<UInputAction> IA_Move;
	UPROPERTY(EditDefaultsOnly,Category = "Personal | Input")
	TObjectPtr<UInputAction> IA_Sprint;
	UPROPERTY(EditDefaultsOnly,Category = "Personal | Input")
	TObjectPtr<UInputAction> IA_Jump;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Input")
	TObjectPtr<UInputAction> IA_Pickup;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Input")
	TObjectPtr<UInputAction> IA_Attack;

	UPROPERTY(EditAnywhere, Category = "Personal | Sound")
	TObjectPtr<USoundBase> GetHitSound;

	UPROPERTY(VisibleAnywhere, Category = "Personal | Information")
	TWeakObjectPtr<AActor> OverlappingItem;

	UPROPERTY(VisibleAnywhere, Category = "Personal | Information")
	TObjectPtr<AWeapon> EquippedWeapon = nullptr;
	UPROPERTY(EditAnywhere, Category = "Personal | Move")
	float WalkSpeed = 400.f;
	UPROPERTY(EditAnywhere, Category = "Personal | Move")
	float RunSpeed = 600.f;

	EWeaponState WeaponState = EWeaponState::EWS_Unequipped;
};
