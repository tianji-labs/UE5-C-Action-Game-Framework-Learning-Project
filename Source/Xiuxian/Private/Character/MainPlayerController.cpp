// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MainPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "HUD/PlayerHeathBarWidget.h"
#include "HUD/MenuWidget.h"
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
}

void AMainPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	//绑定插件的输入
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

	EnhancedInputComponent->BindAction(IA_OpenMenu, ETriggerEvent::Started, this, &AMainPlayerController::OpenMenu);

	InventoryInteractionComponent->BindInput(EnhancedInputComponent);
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

void AMainPlayerController::OpenMenu()
{
	SetPause(true);

	UMenuWidget* MenuWidget = CreateWidget<UMenuWidget>(this, MenuWidgetClass);

	MenuWidget->AddToViewport();

}