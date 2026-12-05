// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/SaveGameWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

#include "Character/MainPlayerController.h"
#include "SaveGame/Subsystem/SaveGameSubsystem.h"

void USaveGameWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!IsValid(Save))
	{
		return;
	}
	Save->OnClicked.AddDynamic(this, &USaveGameWidget::OnSaveButtonClicked);

	if (!IsValid(Load))
	{
		return;
	}
	Load->OnClicked.AddDynamic(this, &USaveGameWidget::OnLoadButtonClicked);

	if(!IsValid(Cancel))
	{
		return;
	}
	Cancel->OnClicked.AddDynamic(this, &USaveGameWidget::OnCancelButtonClicked);

	MainPlayerController = Cast<AMainPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

	if (!IsValid(GetGameInstance()))
	{
		return;
	}
	SaveGameSubsystem = GetGameInstance()->GetSubsystem<USaveGameSubsystem>();

}

void USaveGameWidget::NativeDestruct()
{
	if(IsValid(Save))
	{
		Save->OnClicked.RemoveAll(this);
	}
	if(IsValid(Load))
	{
		Load->OnClicked.RemoveAll(this);
	}
	if(IsValid(Cancel))
	{
		Cancel->OnClicked.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void USaveGameWidget::OnSaveButtonClicked()
{
	if (!MainPlayerController.IsValid())
	{
		return;
	}
	SaveGameSubsystem->SaveGame("SaveSlot1", 0);
}

void USaveGameWidget::OnLoadButtonClicked()
{
	if (!MainPlayerController.IsValid())
	{
		return;
	}
	SaveGameSubsystem->LoadGame("SaveSlot1", 0);
}

void USaveGameWidget::OnCancelButtonClicked()
{
	if (!MainPlayerController.IsValid())
	{
		return;
	}
	MainPlayerController->SwitchUI(EGameUIPage::Menu);
}
