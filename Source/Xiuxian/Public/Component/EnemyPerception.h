// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Perception/AIPerceptionComponent.h"
#include "EnemyPerception.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FPerceptionUpdated, AActor*, bool);
DECLARE_MULTICAST_DELEGATE(FOnTrackLoss);

class AEnemy;


UCLASS()
class XIUXIAN_API UEnemyPerception : public UAIPerceptionComponent
{
	GENERATED_BODY()
	
public:
	FOnTrackLoss OnTrackLoss;

protected:

	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
	void CancelChase();

	TObjectPtr<AEnemy> Enemy;
	FTimerHandle CancelChaseHandle;
};
