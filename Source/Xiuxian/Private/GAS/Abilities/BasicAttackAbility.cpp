// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Abilities/BasicAttackAbility.h"

void UBasicAttackAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(
        Handle,
        ActorInfo,
        ActivationInfo,
        TriggerEventData
    );

    UE_LOG(LogTemp, Warning, TEXT("GA_BasicAttack Activated!"));

    EndAbility(
        Handle,
        ActorInfo,
        ActivationInfo,
        true,
        false
    );
}
