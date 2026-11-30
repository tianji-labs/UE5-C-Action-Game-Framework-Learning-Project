// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_DirectedSelectionOfPath.generated.h"

/**
 * 
 */
UCLASS()
class XIUXIAN_API UBTTask_DirectedSelectionOfPath : public UBTTaskNode
{
	GENERATED_BODY()
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	//选择其它巡逻点进行移动
	bool ChoosePatrolTarget(const TArray<TObjectPtr<AActor>>& PatrolTargets, UBlackboardComponent* Blackboard);

};
