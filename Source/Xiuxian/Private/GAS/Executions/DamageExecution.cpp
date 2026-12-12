// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Executions/DamageExecution.h"

#include "GAS/AttributeSets/TianjiAttributeSet.h"
#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"

struct FDamageStatics
{
	//声明属性捕获定义相当于FGameplayEffectAttributeCaptureDefinition AttackPowerDef;
    DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower);
    DECLARE_ATTRIBUTE_CAPTUREDEF(Defense);
    //定义具体捕获的属性，最后一个参数为Snapshot：属性捕获时，是记录当时的数值，还是在后续执行计算时重新评估数值。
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
    //它是这个函数中的一个静态局部变量，整个程序运行期间只有这一份对象，后续调用会继续使用它之前的状态。
    static FDamageStatics Statics;
    return Statics;
}

UDamageExecution::UDamageExecution()
{
    //Def描述应该如何从 ASC 捕获 AttackPower 的定义对象
    //RelevantAttributesToCapture 是 UGameplayEffectExecutionCalculation 提供的成员容器。注册当前 ExecutionCalculation 需要捕获的属性。
    //这个 ExecutionCalculation 需要这些属性，请在 GE Spec 中准备对应的属性捕获数据。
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
