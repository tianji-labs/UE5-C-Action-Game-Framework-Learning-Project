// Fill out your copyright notice in the Description page of Project Settings.

#include "Item/Weapon.h"
#include"Character/Tianji.h"
#include"Components/SphereComponent.h"
#include"Components/BoxComponent.h"
#include"Kismet/KismetSystemLibrary.h"
#include"Interface/GetHitInterface.h"
#include"Kismet/GameplayStatics.h"

AWeapon::AWeapon()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	SetRootComponent(MeshComponent);

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent->SetupAttachment(MeshComponent);

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	BoxComponent->SetupAttachment(GetRootComponent());
	InitializeBoxComp();

	BoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace Start"));
	BoxTraceStart->SetupAttachment(GetRootComponent());

	BoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace End"));
	BoxTraceEnd->SetupAttachment(GetRootComponent());

}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	//重叠事件
	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &AWeapon::OnSphereBeginOverlap);
	SphereComponent->OnComponentEndOverlap.AddDynamic(this, &AWeapon::OnSphereEndOverlap);
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AWeapon::OnBoxBeginOverlap);

	SetWeaponCollisionEnable(false);
}

void AWeapon::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	SphereComponent->OnComponentBeginOverlap.RemoveAll(this);
	SphereComponent->OnComponentEndOverlap.RemoveAll(this);
	BoxComponent->OnComponentBeginOverlap.RemoveAll(this);

	Super::EndPlay(EndPlayReason);
}

void AWeapon::Equip(USceneComponent* InParent, FName InSocketName, AActor* NewOwner, APawn* NewInstigator)
{

	AttachMeshToSocket(InParent, InSocketName);
	SetOwner(NewOwner);
	SetInstigator(NewInstigator);
}

void AWeapon::AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName)
{
	//吸附设置
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	if (!IsValid(MeshComponent))
	{
		return;
	}

	MeshComponent->AttachToComponent(InParent, TransformRules, InSocketName);
}

void AWeapon::SetSphereNocollision()
{
	if (SphereComponent)
	{
		SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AWeapon::SetWeaponCollisionEnable(const bool& bEnable)
{
	if (!IsValid(BoxComponent)) return;
	if (bEnable)
	{
		BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else if(!bEnable)
	{
		BoxComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AWeapon::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ATianji* Tianji = Cast<ATianji>(OtherActor);
	if (!IsValid(Tianji))
	{
		return;
	}
	Tianji->SetOverlappingItem(this);

}

void AWeapon::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ATianji* Tianji = Cast<ATianji>(OtherActor);
	if (!IsValid(Tianji))
	{
		return;
	}
	Tianji->SetOverlappingItem(nullptr);
}

void AWeapon::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	FHitResult HitResult;

	//先处理伤害
	BoxTrace(HitResult);

	if (!IsValid(HitResult.GetActor()) || !IsValid(GetInstigator()))
	{
		return;
	}
	UGameplayStatics::ApplyDamage(HitResult.GetActor(), 20.f, GetInstigator()->GetController(), this, UDamageType::StaticClass());
	//再处理受击
	ExecuteGetHit(HitResult);

}

void AWeapon::BoxTrace(FHitResult& HitResult)
{
	const FVector Start = BoxTraceStart->GetComponentLocation();
	const FVector End = BoxTraceEnd->GetComponentLocation();

	TArray<AActor*> IgnoreActor;
	IgnoreActor.AddUnique(this);
	IgnoreActor.AddUnique(GetOwner());

	bool bHit;
	bHit = UKismetSystemLibrary::BoxTraceSingle(
		this,
		Start,
		End,
		BoxTraceExtent,
		BoxTraceStart->GetComponentRotation(),
		UEngineTypes::ConvertToTraceType(ECollisionChannel::ECC_EngineTraceChannel2),
		false,
		IgnoreActor,
		bShowBoxDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None,
		HitResult,
		true
	);
}

void AWeapon::ExecuteGetHit(FHitResult& BoxHit)
{
	AActor* GetHitActor = BoxHit.GetActor();
	if (!(GetHitActor && GetHitActor->Implements<UGetHitInterface>())) return;
	IGetHitInterface::Execute_GetHit(GetHitActor, BoxHit.ImpactPoint, GetOwner());
}

void AWeapon::InitializeBoxComp()
{
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxComponent->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	BoxComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
}



