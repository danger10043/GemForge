#include "Player/PlayerAttributeSet.h"

UPlayerAttributeSet::UPlayerAttributeSet()
	: Health(100.0f)
	, MaxHealth(100.0f)
	, MoveSpeed(600.0f)
	, AttackPower(10.0f)
	, CoreActivationInterval(1.0f)
{
}

void UPlayerAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	ClampAttribute(Attribute, NewValue);
}

void UPlayerAttributeSet::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
	Super::PreAttributeBaseChange(Attribute, NewValue);
	ClampAttribute(Attribute, NewValue);
}

void UPlayerAttributeSet::PostAttributeChange(
	const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	if (Attribute == GetMaxHealthAttribute() && GetHealth() > NewValue)
	{
		if (UAbilitySystemComponent* AbilitySystem = GetOwningAbilitySystemComponent())
		{
			AbilitySystem->ApplyModToAttribute(GetHealthAttribute(), EGameplayModOp::Additive, NewValue - GetHealth());
		}
	}
}

void UPlayerAttributeSet::ClampAttribute(const FGameplayAttribute& Attribute, float& Value) const
{
	if (Attribute == GetHealthAttribute())
	{
		Value = FMath::Clamp(Value, 0.0f, GetMaxHealth());
	}
	else if (Attribute == GetCoreActivationIntervalAttribute())
	{
		Value = FMath::Max(Value, 0.05f);
	}
	else
	{
		Value = FMath::Max(Value, 0.0f);
	}
}
