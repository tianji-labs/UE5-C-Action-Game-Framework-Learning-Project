// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/HealthBarWidget.h"
#include "Components/ProgressBar.h"

#include "Component/EnemyAttributeComponent.h"
#include "Enemy/Enemy.h"


void UHealthBarWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
}

void UHealthBarWidget::InitializeEnemy(AEnemy* Enemy)
{	
	if (!IsValid(Enemy))
	{
		return;
	}
	EnemyAttributeComponent = Enemy->FindComponentByClass<UEnemyAttributeComponent>();

	if (!EnemyAttributeComponent.IsValid())
	{
		return;
	}
	EnemyAttributeComponent->OnEnemyHealthChanged.AddUniqueDynamic(this, &UHealthBarWidget::HealthChange);
	HealthBar->SetPercent(EnemyAttributeComponent->GetHealthBarPercent());
}

void UHealthBarWidget::NativeDestruct()
{
	if (EnemyAttributeComponent.IsValid())
	{
		EnemyAttributeComponent->OnEnemyHealthChanged.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UHealthBarWidget::HealthChange(float NewHealthPercent)
{
	if (!IsValid(HealthBar))
	{
		return;
	}
	HealthBar->SetPercent(NewHealthPercent);
}


