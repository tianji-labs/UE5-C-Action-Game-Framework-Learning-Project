// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MainPlayerController.generated.h"

class UPlayerHeathBarWidget;
class UInputMappingContext;
class UInventoryInteractionComponent;
class UMenuWidget;
class UInputAction;

UCLASS()
class XIUXIAN_API AMainPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	AMainPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:

	UPROPERTY(EditDefaultsOnly, Category = "Personal | Component")
	TObjectPtr<UInventoryInteractionComponent> InventoryInteractionComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | Input")
	TObjectPtr<UInputMappingContext> IMC_Tianji;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Input")
	TObjectPtr<UInputMappingContext> IMC_Global;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | Input")
	TObjectPtr<UInputAction> IA_OpenMenu;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | UI")
	TSubclassOf<UPlayerHeathBarWidget> PlayerHealthBarWidgetClass;

	TWeakObjectPtr<UPlayerHeathBarWidget> PlayerHealthBarWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | PersonalAsset")
	TSubclassOf<UMenuWidget> MenuWidgetClass;

	//开始游戏添加人物血条
	void AddHealthBarToViewport();
	//按下ESC打开菜单栏
	void OpenMenu();
};
