// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SaveGameWidget.generated.h"

class UButton;
class AMainPlayerController;
class USaveGameSubsystem;

UCLASS()
class XIUXIAN_API USaveGameWidget : public UUserWidget
{
	GENERATED_BODY()
	
private:
	//绑定回调函数
	virtual void NativeOnInitialized() override;
	//析构UI时移除回调函数
	virtual void NativeDestruct() override;

	UFUNCTION()
	void OnSaveButtonClicked();
	UFUNCTION()
	void OnLoadButtonClicked();
	UFUNCTION()
	void OnCancelButtonClicked();

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Save;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Load;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Cancel;

	TWeakObjectPtr<AMainPlayerController> MainPlayerController;
	TWeakObjectPtr<USaveGameSubsystem> SaveGameSubsystem;

};
