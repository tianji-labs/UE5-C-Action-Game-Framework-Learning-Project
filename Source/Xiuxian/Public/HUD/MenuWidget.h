// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MenuWidget.generated.h"

class UButton;
class AMainPlayerController;

UCLASS()
class XIUXIAN_API UMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;
private:
	UFUNCTION()
	void StartGame();
	UFUNCTION()
	void EndGame();
	UFUNCTION()
	void SettingGame();


	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Start;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Setting;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> End;


	TWeakObjectPtr<AMainPlayerController> MainPlayerController;

};
