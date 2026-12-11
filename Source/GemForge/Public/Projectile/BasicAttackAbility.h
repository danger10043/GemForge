#pragma once

#include "Abilities/GameplayAbility.h"
#include "GameplayEffect.h"
#include "BasicAttackAbility.generated.h"

class ABasicAttackProjectile;

UCLASS()
class GEMFORGE_API UBasicAttackDamageEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UBasicAttackDamageEffect();
};

UCLASS()
class GEMFORGE_API UBasicAttackAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UBasicAttackAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	UPROPERTY(EditDefaultsOnly, Category = "Basic Attack")
	TSubclassOf<ABasicAttackProjectile> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, Category = "Basic Attack")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
};
