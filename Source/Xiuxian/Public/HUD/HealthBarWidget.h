// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBarWidget.generated.h"

class UProgressBar;
class UEnemyAttributeComponent;
class AEnemy;

UCLASS()
class XIUXIAN_API UHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	//接收AttributeComp的广播并绑定设置百分比的回调函数
	void InitializeEnemy(AEnemy* Enemy);

	UPROPERTY(meta = (Bindwidget))
	TObjectPtr<UProgressBar> HealthBar;

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void HealthChange(float NewHealthPercent);

	TWeakObjectPtr<UEnemyAttributeComponent> EnemyAttributeComponent;

	
};
