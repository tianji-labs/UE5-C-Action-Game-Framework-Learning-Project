// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MainPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "HUD/PlayerHeathBarWidget.h"
#include "HUD/MenuWidget.h"
#include "HUD/SaveGameWidget.h"
#include "Inventory/Public/Player/InventoryInteractionComponent.h"

AMainPlayerController::AMainPlayerController()
{
	InventoryInteractionComponent = CreateDefaultSubobject<UInventoryInteractionComponent>(TEXT("InventoryInteractionComponent"));
}

void AMainPlayerController::BeginPlay()
{
	Super::BeginPlay();

	//需要模块"EnhancedInput"
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (IsValid(Subsystem))
	{
		Subsystem->AddMappingContext(IMC_Tianji, 2);
		Subsystem->AddMappingContext(IMC_Global, 0);
	}

	AddHealthBarToViewport();
	MenuWidget = CreateWidget<UMenuWidget>(this, MenuWidgetClass);
	SaveGameWidget = CreateWidget<USaveGameWidget>(this, SaveGameWidgetClass);
}

void AMainPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	//绑定插件的输入
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

	EnhancedInputComponent->BindAction(IA_OpenMenu, ETriggerEvent::Started, this, &AMainPlayerController::HandleOpenMenu);

	InventoryInteractionComponent->BindInput(EnhancedInputComponent);
}

void AMainPlayerController::SwitchUI(EGameUIPage NewPage)
{
	if(CurrentUIPage == NewPage)
	{
		return;
	}

	CloseCurrentUI();

	OpenNewUI(NewPage);

	CurrentUIPage = NewPage;
}

void AMainPlayerController::OpenMenuWidget()
{
	if (!IsValid(MenuWidget))
	{
		return;
	}
	if (!MenuWidget->IsInViewport())
	{
		MenuWidget->AddToViewport();
	}
	else
	{
		MenuWidget->SetVisibility(ESlateVisibility::Visible);
	}
}

void AMainPlayerController::HandleOpenMenu()
{
	SetPause(true);
	SetUIInputMode();
	SwitchUI(EGameUIPage::Menu);
}

void AMainPlayerController::OpenSaveGameWidget()
{
	if (!IsValid(SaveGameWidget))
	{
		return;
	}
	if(!SaveGameWidget->IsInViewport())
	{
		SaveGameWidget->AddToViewport();
	}
	else
	{
		SaveGameWidget->SetVisibility(ESlateVisibility::Visible);
	}
}

void AMainPlayerController::SetGameInputMode()
{
	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
}

void AMainPlayerController::SetUIInputMode()
{
	SetInputMode(FInputModeUIOnly());
	bShowMouseCursor = true;
}

void AMainPlayerController::AddHealthBarToViewport()
{
	if (!IsLocalController() || !IsValid(PlayerHealthBarWidgetClass))
	{
		return;
	}
	PlayerHealthBarWidget = CreateWidget<UPlayerHeathBarWidget>(this, PlayerHealthBarWidgetClass);

	if (!PlayerHealthBarWidget.IsValid())
	{
		return;
	}
	PlayerHealthBarWidget->AddToViewport();
}

void AMainPlayerController::CloseCurrentUI()
{
	switch (CurrentUIPage)
	{
	case EGameUIPage::Menu:
		if (!IsValid(MenuWidget))
		{
			return;
		}
		MenuWidget->SetVisibility(ESlateVisibility::Hidden);
		break;
	case EGameUIPage::SaveGame:
		if (!IsValid(SaveGameWidget))
		{
			return;
		}
		SaveGameWidget->SetVisibility(ESlateVisibility::Hidden);
		break;
	default:
		break;
	}
}

void AMainPlayerController::OpenNewUI(EGameUIPage NewPage)
{
	//打开新UI
	switch (NewPage)
	{

	case EGameUIPage::Menu:
		OpenMenuWidget();
		break;
	case EGameUIPage::SaveGame:
		OpenSaveGameWidget();
		break;
	case EGameUIPage::None:
		SetGameInputMode();
		SetPause(false);
		break;
	default:
		break;
	}
}

