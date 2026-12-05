// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "TianjiSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class XIUXIAN_API UTianjiSaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	UTianjiSaveGame();

	UPROPERTY(VisibleAnywhere, Category = "Personal | Basic")
	FString PlayerName;

	UPROPERTY(VisibleAnywhere, Category = "Personal | Basic")
	FString SaveSlotName;

	UPROPERTY(VisibleAnywhere, Category = "Personal | Basic")
	uint32 UserIndex;

	UPROPERTY(VisibleAnywhere, Category = "Personal | Basic")
	FVector PlayerLocation;
};
