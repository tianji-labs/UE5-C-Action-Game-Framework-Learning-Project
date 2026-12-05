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
class USaveGameWidget;

UENUM()
enum class EGameUIPage : uint8
{
	None,
	Menu,
	SaveGame,
	Setting
};

UCLASS()
class XIUXIAN_API AMainPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	AMainPlayerController();

	//统一切换UI入口
	void SwitchUI(EGameUIPage NewPage);

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	//按下ESC打开菜单栏
	void HandleOpenMenu();
	//如果不在视口中就添加到视口，如果已经在视口中就设置为可见
	void OpenMenuWidget();
	void OpenSaveGameWidget();
	//打开或关闭UI切换输入模式
	void SetGameInputMode();
	void SetUIInputMode();
	//开始游戏添加人物血条
	void AddHealthBarToViewport();

	void CloseCurrentUI();
	void OpenNewUI(EGameUIPage NewPage);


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
	UPROPERTY()
	TWeakObjectPtr<UPlayerHeathBarWidget> PlayerHealthBarWidget;

	UPROPERTY(EditAnywhere, Category = "Personal | UI")
	TSubclassOf<USaveGameWidget> SaveGameWidgetClass;
	UPROPERTY()
	TObjectPtr<USaveGameWidget> SaveGameWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | UI")
	TSubclassOf<UMenuWidget> MenuWidgetClass;
	UPROPERTY()
	TObjectPtr<UMenuWidget> MenuWidget;
	UPROPERTY(VisibleAnywhere, Category = "Personal | UI")
	EGameUIPage CurrentUIPage = EGameUIPage::None;
};
