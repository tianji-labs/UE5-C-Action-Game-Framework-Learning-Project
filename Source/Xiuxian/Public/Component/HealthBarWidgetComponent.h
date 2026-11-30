
#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "HealthBarWidgetComponent.generated.h"

class UHealthBarWidget;
class UEnemyAttributeComponent;
class UEnemyPerception;

UCLASS()
class XIUXIAN_API UHealthBarWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UFUNCTION()
	void VisibilityHandle(float NewHealthPercent);
	void TrackLossHandle();
	void SetHealthbar();



	UPROPERTY(EditDefaultsOnly, Category = "HealthBar")
	TSubclassOf<UHealthBarWidget> HealthBarWidgetClass; //À¶Í¼
	UPROPERTY()
	TObjectPtr<UHealthBarWidget> HealthBarWidget; //ÊµÀý

	TWeakObjectPtr<UEnemyAttributeComponent> EnemyAttributeComponent;
	TWeakObjectPtr<UEnemyPerception> EnemyPerception;




};
