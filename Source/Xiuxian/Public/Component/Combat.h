// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Character/StateType.h"
#include "Combat.generated.h"

class ATianji;
class UAttributeComponent;
class UAnimMontage;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class XIUXIAN_API UCombat : public UActorComponent
{
	GENERATED_BODY()

public:	
	UCombat();
	//有限状态机入口
	void ChangeCombatState(EPlayerCombatState NewState);
	//设置死亡后的状态和碰撞
	void HandleDeath(AActor* Hitter);

	FORCEINLINE EPlayerCombatState GetPlayerCombatState() const { return PlayerCombatState; }
	FORCEINLINE EPlayerLifeState GetPlayerLifeState() const { return PlayerLifeState; } 
	FORCEINLINE void SetHitter(AActor* NewHitter) { Attacker = NewHitter; }

	UFUNCTION(BlueprintCallable)
	EDeathPose GetDeathPose() const { return DeathPose; }

protected:
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	//接收动画的广播后调用AWeapon的SetWeaponCollisionEnable
	UFUNCTION()
	void HandleWeaponCollision(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPointPayload);

	//播放攻击动画并绑定动画结束的回调函数
	void PlayAttackMontage();
	void HandleAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	//根据角度播放对应受击动画并绑定动画结束的回调函数
	void PlayGetHitMontage(AActor* Hitter);
	//根据攻击者与自身位置计算角度
	double ObtainAngleForAnim(AActor* Hitter);
	void HandleGetHitMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	//根据角度播放对应死亡动画
	void DeadAnim(AActor* Hitter);

	//根据枚举类型播放动画
	void PlayMontageSection(UAnimMontage* Montage, const FName& SectionName);

	//以下为有限状态机主要函数
	bool CanChangeState(EPlayerCombatState NewState);
	void ExitState();
	void EnterState(EPlayerCombatState NewState);

	UPROPERTY(VisibleAnywhere, Category = "Personal | Combat")
	TObjectPtr<AActor> Owner;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Comabt")
	TObjectPtr<ATianji> Tianji;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | Montage")
	TObjectPtr<UAnimMontage> AttackMontage;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Montage")
	TArray<FName> AttackMontageSections;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Montage")
	TObjectPtr<UAnimMontage> DeadMontage;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Montage")
	TObjectPtr<UAnimMontage> GetHitMontage;

	UPROPERTY(VisibleAnywhere, Category = "Personal | State")
	EPlayerCombatState PlayerCombatState = EPlayerCombatState::EPCS_Unoccupied;
	UPROPERTY(VisibleAnywhere, Category = "Personal | State")
	EPlayerLifeState PlayerLifeState = EPlayerLifeState::EPLS_Alive;
	UPROPERTY(VisibleAnywhere, Category = "Personal | State")
	EDeathPose DeathPose = EDeathPose::EDP_None;

	TWeakObjectPtr<UAttributeComponent> AttributeComponent;

	TWeakObjectPtr<AActor> Attacker;
	FOnMontageEnded OnAttackMontageEnded;
	FOnMontageEnded OnGetHitMontageEnded;

};
