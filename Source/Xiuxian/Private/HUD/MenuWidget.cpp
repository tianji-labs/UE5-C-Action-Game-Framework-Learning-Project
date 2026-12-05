// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/MenuWidget.h"
#include"Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include"GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

#include "Character/MainPlayerController.h"

void UMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!IsValid(Start))
	{
		return;
	}
	Start->OnClicked.AddDynamic(this, &UMenuWidget::StartGame);

	if (!IsValid(Start))
	{
		return;
	}
	End->OnClicked.AddDynamic(this, &UMenuWidget::EndGame);


	if (!IsValid(Setting))
	{
		return;
	}
	Setting->OnClicked.AddDynamic(this, &UMenuWidget::SettingGame);

	MainPlayerController = Cast<AMainPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
}

void UMenuWidget::NativeDestruct()
{
	if (IsValid(Start))
	{
		Start->OnClicked.RemoveAll(this);
	}
	if (IsValid(End))
	{
		End->OnClicked.RemoveAll(this);
	}
	if (IsValid(Setting))
	{
		Setting->OnClicked.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UMenuWidget::StartGame()
{
	if (!MainPlayerController.IsValid())
	{
		return;
	}

	MainPlayerController->SwitchUI(EGameUIPage::None);
}

void UMenuWidget::EndGame()
{
	if (!MainPlayerController.IsValid())
	{
		return;
	}
	UKismetSystemLibrary::QuitGame(GetWorld(), MainPlayerController.Get(), EQuitPreference::Quit, false);

}

void UMenuWidget::SettingGame()
{
	if (!MainPlayerController.IsValid())
	{
		return;
	}
	MainPlayerController->SwitchUI(EGameUIPage::SaveGame);
}


