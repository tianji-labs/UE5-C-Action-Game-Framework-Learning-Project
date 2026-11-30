// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_DeathHandle.generated.h"

class UBehaviorTreeComponent;


UCLASS()
class XIUXIAN_API UBTTask_DeathHandle : public UBTTaskNode
{
	GENERATED_BODY()
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
	//动画结束时结束当前节点
	void OnMontageEnd(UAnimMontage* Montage, bool bInterrupted);


	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetActorKey;

	UBehaviorTreeComponent* BehaviorTreeComp = nullptr;

	FOnMontageEnded OnDeathMontageEnded;



};
