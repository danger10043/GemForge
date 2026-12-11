#pragma once

#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "PlayerAttributeSet.generated.h"

UCLASS()
class GEMFORGE_API UPlayerAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UPlayerAttributeSet();

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData Health;
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UPlayerAttributeSet, Health)
	GAMEPLAYATTRIBUTE_VALUE_GETTER(Health)

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData MaxHealth;
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UPlayerAttributeSet, MaxHealth)
	GAMEPLAYATTRIBUTE_VALUE_GETTER(MaxHealth)

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData MoveSpeed;
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UPlayerAttributeSet, MoveSpeed)
	GAMEPLAYATTRIBUTE_VALUE_GETTER(MoveSpeed)

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData AttackPower;
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UPlayerAttributeSet, AttackPower)
	GAMEPLAYATTRIBUTE_VALUE_GETTER(AttackPower)

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData CoreActivationInterval;
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UPlayerAttributeSet, CoreActivationInterval)
	GAMEPLAYATTRIBUTE_VALUE_GETTER(CoreActivationInterval)

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

private:
	void ClampAttribute(const FGameplayAttribute& Attribute, float& Value) const;
};
