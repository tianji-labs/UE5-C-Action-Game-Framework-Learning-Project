// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon.generated.h"

class USphereComponent;
class UBoxComponent;

UCLASS()
class XIUXIAN_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeapon();
	//放置武器到插槽并设置拥有者与发起者
	void Equip(USceneComponent* InParent, FName InSocketName, AActor* NewOwner, APawn* NewInstigator);

	void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName);

	void SetSphereNocollision();

	void SetWeaponCollisionEnable(const bool& bEnable);
protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	//Sphere重叠调用Tianji的SetOverlappingItem
	UFUNCTION()
	virtual void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	//调用BoxTrace获取命中结果
	UFUNCTION()
	virtual void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void BoxTrace(FHitResult& HitResult);
	void ExecuteGetHit(FHitResult& BoxHit);

	//BoxComp参数默认设置
	void InitializeBoxComp();

	UPROPERTY(EditDefaultsOnly, Category = "Personal | Mesh")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | Sphere")
	TObjectPtr<USphereComponent> SphereComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Personal | BoxTrace")
	TObjectPtr<UBoxComponent> BoxComponent;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | BoxTrace")
	TObjectPtr<USceneComponent> BoxTraceStart;
	UPROPERTY(EditDefaultsOnly, Category = "Personal | BoxTrace")
	TObjectPtr<USceneComponent> BoxTraceEnd;
	UPROPERTY(EditAnywhere, Category = "Personal | BoxTrace")
	FVector BoxTraceExtent = FVector(5.f);		//盒子半边长
	UPROPERTY(EditAnywhere, Category = "Personal | BoxTrace")
	bool bShowBoxDebug = false;


};
