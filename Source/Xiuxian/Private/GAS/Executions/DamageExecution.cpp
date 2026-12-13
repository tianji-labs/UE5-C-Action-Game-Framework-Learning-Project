// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Executions/DamageExecution.h"

#include "GAS/AttributeSets/TianjiAttributeSet.h"
#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"

struct FDamageStatics
{
    DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower);
    DECLARE_ATTRIBUTE_CAPTUREDEF(Defense);

    FDamageStatics()
    {
        DEFINE_ATTRIBUTE_CAPTUREDEF(
            UTianjiAttributeSet,
            AttackPower,
            Source,
            true
        );

        DEFINE_ATTRIBUTE_CAPTUREDEF(
            UTianjiAttributeSet,
            Defense,
            Target,
            false
        );
    }
};

static const FDamageStatics& DamageStatics()
{
    static FDamageStatics Statics;
    return Statics;
}

UDamageExecution::UDamageExecution()
{
    //RelevantAttributesToCapture 是 UGameplayEffectExecutionCalculation 提供的成员容器。注册当前 ExecutionCalculation 需要捕获的属性。
    RelevantAttributesToCapture.Add(DamageStatics().AttackPowerDef);

    RelevantAttributesToCapture.Add(DamageStatics().DefenseDef);
}

void UDamageExecution::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
    //Specification-规格，一次具体的 GameplayEffect 应用规格。【某一次应用该 GE 时形成的具体数据】
    const FGameplayEffectSpec& Spec =ExecutionParams.GetOwningSpec();

    // 获取 Source 和 Target 的 GameplayTag【FAggregatorEvaluateParameters 告诉 GAS：在计算某个捕获属性的数值时，应该考虑哪些 Source Tag 和 Target Tag。】
    //聚合器评估参数
    FAggregatorEvaluateParameters EvaluationParameters;

    EvaluationParameters.SourceTags =Spec.CapturedSourceTags.GetAggregatedTags();

    EvaluationParameters.TargetTags =Spec.CapturedTargetTags.GetAggregatedTags();

    // 获取攻击力
    float AttackPower = 0.f;

    ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
        DamageStatics().AttackPowerDef,
        EvaluationParameters,
        AttackPower
    );

    // 获取防御力
    float Defense = 0.f;

    ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
        DamageStatics().DefenseDef,
        EvaluationParameters,
        Defense
    );

    // 计算最终伤害
    const float Damage = FMath::Max(
        1.f,
        AttackPower - Defense
    );

    // 输出 Health 的负向 Modifier
    OutExecutionOutput.AddOutputModifier(
        FGameplayModifierEvaluatedData(
            UTianjiAttributeSet::GetHealthAttribute(),
            EGameplayModOp::Additive,
            -Damage
        )
    );
}
