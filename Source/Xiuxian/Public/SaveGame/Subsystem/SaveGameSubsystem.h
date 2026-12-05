// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "SaveGameSubsystem.generated.h"

class UTianjiSaveGame;
class USaveGame;

UCLASS()
class XIUXIAN_API USaveGameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	//初始化绑定回调函数
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	//反初始化解绑回调函数
	virtual void Deinitialize() override;
	//异步保存（位置）
	UFUNCTION(BlueprintCallable, Category = "Personal | SaveGame")
	void SaveGame(FString SaveSlotName, int32 UserIndex);
	UFUNCTION(BlueprintCallable, Category = "Personal | SaveGame")
	void LoadGame(FString SaveSlotName, int32 UserIndex);

private:
	void OnSaveGameComplete(const FString& SaveSlotName, const int32 UserIndex, bool bSuccess);
	void OnLoadGameComplete(const FString& SaveSlotName, const int32 UserIndex, USaveGame* LoadedGame);

	UPROPERTY()
	TObjectPtr<UTianjiSaveGame> TianjiSaveGame;

	FAsyncSaveGameToSlotDelegate SavedDelegate;
	FAsyncLoadGameFromSlotDelegate LoadedDelegate;
};
