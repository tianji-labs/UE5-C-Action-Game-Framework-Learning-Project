
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, NewHealthPercent);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class XIUXIAN_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UAttributeComponent();

	FORCEINLINE float GetCurrentHealth() const { return CurrentHealth; }

	FORCEINLINE void SetCurrentHealth(float NewCurrentHealth) { CurrentHealth = NewCurrentHealth; }

	FORCEINLINE bool IsDead() const { return CurrentHealth <= 0.f; }

	//获取当前生命百分比
	float GetHealthBarPercent() const;

	FOnHealthChanged OnHealthChanged;

protected:
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	//收到伤害时广播当前百分比
	UFUNCTION()
	virtual void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);

	UPROPERTY(EditAnywhere, Category = "Personal | Attribute")
	float MaxHealth = 100.f;
	UPROPERTY(VisibleAnywhere, Category = "Personal | Attribute")
	float CurrentHealth = 100.f;

};
