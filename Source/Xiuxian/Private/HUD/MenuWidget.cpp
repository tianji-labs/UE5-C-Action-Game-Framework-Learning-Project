// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/MenuWidget.h"
#include"Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include"GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

void UMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(Start))
	{
		Start->OnClicked.AddDynamic(this, &UMenuWidget::StartGame);
	}
	if (IsValid(Start))
	{
		End->OnClicked.AddDynamic(this, &UMenuWidget::EndGame);
	}
	//构造UI时用鼠标控制输入
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (IsValid(PC))
	{
		PC->bShowMouseCursor = true;
		FInputModeUIOnly UIMode;
		PC->SetInputMode(UIMode);
	}
}

void UMenuWidget::NativeDestruct()
{
	if (IsValid(Start))
	{
		Start->OnClicked.RemoveAll(this);
	}
	if (IsValid(Start))
	{
		End->OnClicked.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UMenuWidget::StartGame()
{
	SetVisibility(ESlateVisibility::Hidden);

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (IsValid(PC))
	{
		PC->SetPause(false);
		PC->bShowMouseCursor = false;
		FInputModeGameOnly GameMode;
		PC->SetInputMode(GameMode);
	}
}

void UMenuWidget::EndGame()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (IsValid(PC))
	{
		UKismetSystemLibrary::QuitGame(GetWorld(), PC, EQuitPreference::Quit, false);
	}
}
