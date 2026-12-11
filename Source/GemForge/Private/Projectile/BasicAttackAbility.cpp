#include "Projectile/BasicAttackAbility.h"

#include "Engine/World.h"
#include "NativeGameplayTags.h"
#include "Player/MainPlayer.h"
#include "Player/PlayerAttributeSet.h"
#include "Projectile/BasicAttackProjectile.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_DamageAmount, "Damage.Amount");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_DamageNeutral, "Damage.Type.Neutral");

UBasicAttackDamageEffect::UBasicAttackDamageEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FSetByCallerFloat DamageAmount;
	DamageAmount.DataTag = TAG_DamageAmount;
	FGameplayModifierInfo& Modifier = Modifiers.AddDefaulted_GetRef();
	Modifier.Attribute = UPlayerAttributeSet::GetHealthAttribute();
	Modifier.ModifierOp = EGameplayModOp::Additive;
	Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(DamageAmount);
}

UBasicAttackAbility::UBasicAttackAbility()
{
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
	ProjectileClass = ABasicAttackProjectile::StaticClass();
	DamageEffectClass = UBasicAttackDamageEffect::StaticClass();
}

void UBasicAttackAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	AMainPlayer* Player = Cast<AMainPlayer>(ActorInfo->AvatarActor.Get());
	const FGameplayEffectSpecHandle Spec = MakeOutgoingGameplayEffectSpec(DamageEffectClass);
	if (!Player || !ProjectileClass || !Spec.IsValid() || !CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const float AttackPower = Player->GetAbilitySystemComponent()->GetNumericAttribute(
		UPlayerAttributeSet::GetAttackPowerAttribute());
	Spec.Data->SetSetByCallerMagnitude(TAG_DamageAmount, -AttackPower);
	Spec.Data->AddDynamicAssetTag(TAG_DamageNeutral);

	const FVector Direction = Player->GetAimDirection();
	const FTransform SpawnTransform(Direction.Rotation(), Player->GetActorLocation());
	ABasicAttackProjectile* Projectile = Player->GetWorld()->SpawnActorDeferred<ABasicAttackProjectile>(
		ProjectileClass, SpawnTransform, Player, Player, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	if (Projectile)
	{
		Projectile->InitializeImpactEffect(Spec);
		Projectile->FinishSpawning(SpawnTransform);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, Projectile == nullptr);
}
