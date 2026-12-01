// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/Task/BTTask_DeathHandle.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

#include "Component/EnemyAIController.h"
#include "Enemy/Enemy.h"

EBTNodeResult::Type UBTTask_DeathHandle::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{

	if (!IsValid(OwnerComp.GetAIOwner()))
	{
		return EBTNodeResult::Failed;
	}
	AEnemy* Enemy = Cast<AEnemy>(OwnerComp.GetAIOwner()->GetPawn());
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();

	if (!IsValid(Enemy) || !IsValid(Blackboard))
	{
		return EBTNodeResult::Failed;
	}
	UObject* TargetObject = Blackboard->GetValueAsObject(TargetActorKey.SelectedKeyName);
	AActor* TargetActor = Cast<AActor>(TargetObject);

	//动画结束后完成Task
	if (!IsValid(TargetActor))
	{
		return EBTNodeResult::Failed;
	}
	OnDeathMontageEnded.BindUObject(this, &UBTTask_DeathHandle::OnMontageEnd);

	//播放失败返回failed
	if (!Enemy->PlayDeathMontage(TargetActor, OnDeathMontageEnded))
	{
		BehaviorTreeComp = nullptr;
		return EBTNodeResult::Failed;
	}
	//死亡处理
	Enemy->Die();

	return EBTNodeResult::InProgress;
}

//暂时停用，因为目前没有使用的情况，若使用需要加Wait节点防止反复执行死亡任务
void UBTTask_DeathHandle::OnMontageEnd(UAnimMontage* Montage, bool bInterrupted)
{
	if (!BehaviorTreeComp)
	{
		return;
	}
	FinishLatentTask(*BehaviorTreeComp, bInterrupted ? EBTNodeResult::Failed : EBTNodeResult::Succeeded);

	BehaviorTreeComp = nullptr;
}
