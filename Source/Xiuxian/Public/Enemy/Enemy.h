// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/GetHitInterface.h"
#include"Character/StateType.h"
#include "AbilitySystemInterface.h"
#include "Enemy.generated.h"

class UAnimMontage;
class UEnemyPerception;
class UAISenseConfig_Sight;
class AAIController;
class UEnemyAttributeComponent;
class USphereComponent;
class AWeapon;
class UBlackboardComponent;
class UHealthBarWidgetComponent;
class UAbilitySystemComponent;
class UTianjiAttributeSet;

UCLASS()
class XIUXIAN_API AEnemy : public ACharacter , public IGetHitInterface, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AEnemy();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//播放动画同时给该montage绑定传入的结束委托,播放失败返回false
	bool PlayAttackMontage(const FOnMontageEnded& EndDelegate);
	bool PlayGetHitMontage(AActor* Hitter,const FOnMontageEnded& EndDelegate);
	bool PlayDeathMontage(AActor* Hitter, const FOnMontageEnded& EndDelegate);

	void UpdateSpeed(float NewSpeed);
	//处理死亡后的碰撞和状态并延迟5秒销毁
	void Die();
	//通过Enemy直接获取黑板组件
	UBlackboardComponent* GetBlackboardComponent() const;

	FORCEINLINE TArray<TObjectPtr<AActor>> GetPatrolTargets() const { return PatrolTargets; }
	FORCEINLINE EDeathPose GetDeathPose() const { return DeathPose; }
	FORCEINLINE AWeapon* GetDeafaultWeapon() const { return DeafaultWeapon; }
protected:
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	//进入或离开攻击范围设置黑板值
	UFUNCTION()
	void AttackRangeBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void AttackRangeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	//接收动画广播开启武器碰撞
	UFUNCTION()
	void SetWeaponCollidion(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPointPayload);
	//设置黑板值并播放受击音效
	void GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter);
	//给插槽RightHandWeapon装上武器
	void EquipDefaultWeapon();
	//播放montage某段动画
	bool PlaySectionMontage(FName Section, UAnimMontage* Montage);
	//获取袭击者与自身的角度
	double ObtainAngleForAnim(AActor* Hitter);


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Personal | GAS", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Personal | GAS", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTianjiAttributeSet> AttributeSet;

	UPROPERTY(VisibleAnywhere, Category = "Personal | Controller")
	TObjectPtr<AAIController> AIController;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Perception")
	TObjectPtr<UEnemyPerception> EnemyPerception;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Perception")
	TObjectPtr<UAISenseConfig_Sight> SightConfig;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Attack")
	TObjectPtr<USphereComponent> AttackRangeSphere; 
	UPROPERTY(EditAnywhere, Category = "Personal | Attack")
	double AttackRadius = 170.f;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Montage")
	TObjectPtr<UAnimMontage> AttackMontage;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Montage")
	TObjectPtr<UAnimMontage> GetHitMontage;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Montage")
	TObjectPtr<UAnimMontage> DeadMontage;
	UPROPERTY(EditAnywhere, Category = "Personal | Patrol")
	TArray<TObjectPtr<AActor>> PatrolTargets;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Attribute")
	TObjectPtr<UEnemyAttributeComponent> EnemyAttributeComponent;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Healthbar")
	TObjectPtr<UHealthBarWidgetComponent> HealthBarWidgetComponent;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Weapon")
	TSubclassOf<AWeapon> WeaponClass;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Weapon")
	TObjectPtr<AWeapon> DeafaultWeapon;
	UPROPERTY(EditAnywhere, Category = "Personal | Sound")
	TObjectPtr<USoundBase> GetHitSound;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | DestructionTime")
	float DestructionTime = 5.f;
	EDeathPose DeathPose = EDeathPose::EDP_None;


};
