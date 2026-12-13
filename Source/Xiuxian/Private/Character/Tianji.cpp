// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Tianji.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include"Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"

#include "GAS/AttributeSets/TianjiAttributeSet.h"
#include "Item/Weapon.h"
#include "Component/Combat.h"
#include "Component/AttributeComponent.h"


ATianji::ATianji()
{
	PrimaryActorTick.bCanEverTick = false;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 400.f;
	SpringArm->bUsePawnControlRotation = true;  //弹簧臂跟随玩家视角

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	MovementComponent = GetCharacterMovement();
	MovementComponent->bOrientRotationToMovement = true;
	MovementComponent->RotationRate = FRotator(0.f, 360.f, 0.f);

	bUseControllerRotationYaw = false;  //本体不随控制器转动

	Combat = CreateDefaultSubobject<UCombat>(TEXT("Combat"));

	AttributeComponent = CreateDefaultSubobject<UAttributeComponent>(TEXT("AttributeComponent"));


	AbilitySystemComponent =CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));

	AttributeSet =CreateDefaultSubobject<UTianjiAttributeSet>(TEXT("AttributeSet"));
}

void ATianji::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	if (!IsValid(EnhancedInputComponent))
	{
		return;
	}
	EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ATianji::Move);
	EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Completed, this, &ATianji::Release);
	EnhancedInputComponent->BindAction(IA_Jump, ETriggerEvent::Started, this, &ATianji::Jump);
	EnhancedInputComponent->BindAction(IA_Sprint, ETriggerEvent::Started, this, &ATianji::Sprint);
	EnhancedInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ATianji::Look);
	EnhancedInputComponent->BindAction(IA_Pickup, ETriggerEvent::Started, this, &ATianji::Pickup);
	EnhancedInputComponent->BindAction(IA_Attack, ETriggerEvent::Started, this, &ATianji::Attack);
}

void ATianji::BeginPlay()
{
	Super::BeginPlay();

	MovementComponent = GetCharacterMovement();

	if(!IsValid(AbilitySystemComponent))
	{
		return;
	}
	//把AttributeSet 注册到 ASC 中
	AbilitySystemComponent->AddSpawnedAttribute(AttributeSet);
	//初始化 GAS 的 ActorInfo
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	if(!IsValid(BasicAttackAbilityClass))
	{
		return;
	}
	//授予ASC基础攻击的能力
	FGameplayAbilitySpec AbilitySpec (BasicAttackAbilityClass,1);

	BasicAttackAbilityHandle = AbilitySystemComponent->GiveAbility(AbilitySpec);


	//定义GameplayTag
	AttackingTag = FGameplayTag::RequestGameplayTag(FName("State.Combat.Attacking"));

}

UAbilitySystemComponent* ATianji::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ATianji::Look(const FInputActionValue& Value)
{
	FVector2D LookInput = Value.Get<FVector2D>();

	// 水平旋转（Yaw）：改变 Pawn 的朝向
	AddControllerYawInput(LookInput.X);
	// 垂直旋转（Pitch）：改变相机俯仰
	AddControllerPitchInput(-LookInput.Y);

}

void ATianji::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (!IsValid(Combat))
	{
		return;
	}
	const bool bCanMove = Combat->GetPlayerCombatState() == EPlayerCombatState::EPCS_Unoccupied && Combat->GetPlayerLifeState() == EPlayerLifeState::EPLS_Alive;

	if (!bCanMove)
	{
		return;
	}
	if (!IsValid(Controller))
	{
		return;
	}
	const FRotator YawRot(0, Controller->GetControlRotation().Yaw, 0);
	const FVector ForwardDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector RightDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
	AddMovementInput(ForwardDir, MovementVector.X);
	AddMovementInput(RightDir, MovementVector.Y);
}

void ATianji::Release(const FInputActionValue& Value)
{
	if (!IsValid(MovementComponent))
	{
		return;
	}
	const bool bIsMove = UKismetMathLibrary::VSizeXY(MovementComponent->Velocity) > 0.f;

	if (!bIsMove)
	{
		return;
	}
	MovementComponent->MaxWalkSpeed = WalkSpeed;
}

void ATianji::Sprint()
{
	if (!IsValid(MovementComponent))
	{
		return;
	}
	const bool bCanSprint = UKismetMathLibrary::VSizeXY(MovementComponent->Velocity) > 0.f;

	if (!bCanSprint)
	{
		return;
	}
	MovementComponent->MaxWalkSpeed = RunSpeed;
}

void ATianji::Jump()
{
	if (!IsValid(Combat))
	{
		return;
	}
	const bool bCanJump = Combat->GetPlayerCombatState() == EPlayerCombatState::EPCS_Unoccupied && Combat->GetPlayerLifeState() == EPlayerLifeState::EPLS_Alive;
	if (!bCanJump)
	{
		return;
	}
	Super::Jump();
}

void ATianji::Pickup()
{
	///////////////////
	TestApplyDamageEffect();

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->TryActivateAbility(
			BasicAttackAbilityHandle
		);
	}

	AWeapon* OverlappingWeapon = Cast<AWeapon>(OverlappingItem);

	if (!IsValid(OverlappingWeapon))
	{
		return;
	}
	PickupWeapon(OverlappingWeapon);

}

void ATianji::PickupWeapon(AWeapon* Weapon)
{
	if (Weapon)
	{
		Weapon->Equip(GetMesh(), FName("R_HandSocket"), this, this);
		OverlappingItem = nullptr;
		Weapon->SetSphereNocollision();
		Weapon->SetWeaponCollisionEnable(false);
		WeaponState = EWeaponState::EWS_CloseCombatOneHand;
		EquippedWeapon = Weapon;
	}
}

void ATianji::Attack()
{

	if (!IsValid(Combat))
	{
		return;
	}
	Combat->ChangeCombatState(EPlayerCombatState::EPCS_Attacking);
	///////////////////
	AbilitySystemComponent->AddLooseGameplayTag(AttackingTag, 1.0f);
	if(AbilitySystemComponent->HasMatchingGameplayTag(AttackingTag))
	{
		UE_LOG(LogTemp, Warning, TEXT("GameplayTag: %s is added"), *AttackingTag.ToString());
	}
}
	
void ATianji::GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter)
{
	if (!IsValid(Combat))
	{
		return;
	}
	//设置袭击者
	Combat->SetHitter(Hitter);

	const bool bIsDead = IsValid(AttributeComponent) && AttributeComponent->IsDead();
	//若死亡则处理状态与碰撞
	if (bIsDead)
	{
		Combat->HandleDeath(Hitter);
	}
	//切换受击状态
	Combat->ChangeCombatState(EPlayerCombatState::EPCS_HitReact);

	if (!IsValid(GetHitSound))
	{
		return;
	}
	//播放受击音效
	UGameplayStatics::PlaySoundAtLocation(this, GetHitSound, ImpactPoint);
}

void ATianji::TestApplyDamageEffect()
{
	if (!IsValid(AbilitySystemComponent))
	{
		return;
	}

	if(!TakeDamageEffectClass)
	{
		return;
	}

	UGameplayEffect* DamageEffect = TakeDamageEffectClass->GetDefaultObject<UGameplayEffect>();

	const FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();

	AbilitySystemComponent->ApplyGameplayEffectToSelf(DamageEffect,1.f,EffectContext);

	UE_LOG(LogTemp, Warning, TEXT("AttributeHealth: %f"), AttributeSet->GetHealth());
}




