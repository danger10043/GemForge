#pragma once

#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "ProjectileBase.generated.h"

class UProjectileMovementComponent;
class USphereComponent;

UCLASS(Abstract, Blueprintable)
class GEMFORGE_API AProjectileBase : public AActor
{
	GENERATED_BODY()

public:
	AProjectileBase();

	void InitializeImpactEffect(const FGameplayEffectSpecHandle& EffectSpec);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<USphereComponent> CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

private:
	UFUNCTION()
	void OnTargetOverlap(UPrimitiveComponent* Component, AActor* OtherActor,
		UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnProjectileStopped(const FHitResult& Hit);

	FGameplayEffectSpecHandle ImpactEffect;
	bool bImpactConsumed = false;
};
