// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/PlayerHeathBarWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Component/AttributeComponent.h"


void UPlayerHeathBarWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	PlayerPawn = GetOwningPlayerPawn();

	if (!PlayerPawn.IsValid())
	{
		return;
	}
	AttributeComponent = PlayerPawn->FindComponentByClass<UAttributeComponent>();

	if (!AttributeComponent.IsValid())
	{
		return;
	}
	AttributeComponent->OnHealthChanged.AddDynamic(this, &UPlayerHeathBarWidget::SetHealthPercent);

	SetHealthPercent(AttributeComponent->GetHealthBarPercent());
}

void UPlayerHeathBarWidget::NativeDestruct()
{
	if (!AttributeComponent.IsValid()) return;
	AttributeComponent->OnHealthChanged.RemoveDynamic(this, &UPlayerHeathBarWidget::SetHealthPercent);

	Super::NativeDestruct();
}

void UPlayerHeathBarWidget::SetHealthPercent(float Percent)
{
	if (HealthBar->GetPercent() == 0.f) return;
	HealthBar->SetPercent(Percent);
}
