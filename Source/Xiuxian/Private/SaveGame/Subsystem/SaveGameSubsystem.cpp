// Fill out your copyright notice in the Description page of Project Settings.


#include "SaveGame/Subsystem/SaveGameSubsystem.h"
#include "Kismet/GameplayStatics.h"

#include "SaveGame/Data/TianjiSaveGame.h"
#include "Character/Tianji.h"

void USaveGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	SavedDelegate.BindUObject(this, &USaveGameSubsystem::OnSaveGameComplete);
	LoadedDelegate.BindUObject(this, &USaveGameSubsystem::OnLoadGameComplete);
}

void USaveGameSubsystem::Deinitialize()
{

	Super::Deinitialize();
}

void USaveGameSubsystem::SaveGame(FString SaveSlotName, int32 UserIndex)
{
	TianjiSaveGame = Cast<UTianjiSaveGame>(UGameplayStatics::CreateSaveGameObject(UTianjiSaveGame::StaticClass()));

	ATianji* PlayerCharacter = Cast<ATianji>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if(!IsValid(PlayerCharacter))
	{
		return;
	}
	TianjiSaveGame->PlayerLocation = PlayerCharacter->GetActorLocation();

	UGameplayStatics::AsyncSaveGameToSlot(TianjiSaveGame, SaveSlotName, UserIndex, SavedDelegate);
}

void USaveGameSubsystem::LoadGame(FString SaveSlotName, int32 UserIndex)
{
	UGameplayStatics::AsyncLoadGameFromSlot(SaveSlotName, UserIndex, LoadedDelegate);
}

void USaveGameSubsystem::OnSaveGameComplete(const FString& SaveSlotName, const int32 UserIndex, bool bSuccess)
{
	if(bSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("SaveGame Success!"));
		UE_LOG(LogTemp, Warning, TEXT("SaveSlot: %s,UserIndex: %d"), *SaveSlotName, UserIndex);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SaveGame Failed!"));
	}
}

void USaveGameSubsystem::OnLoadGameComplete(const FString& SaveSlotName, const int32 UserIndex, USaveGame* LoadedGame)
{
	if(LoadedGame)
	{
		UE_LOG(LogTemp, Warning, TEXT("LoadGame Success!"));
		UE_LOG(LogTemp, Warning, TEXT("LoadSlot: %s,UserIndex: %d"), *SaveSlotName, UserIndex);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("LoadGame Failed!"));
	}
}
