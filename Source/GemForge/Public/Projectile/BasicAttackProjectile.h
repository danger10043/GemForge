#pragma once

#include "Projectile/ProjectileBase.h"
#include "BasicAttackProjectile.generated.h"

class UNiagaraComponent;
class UStaticMeshComponent;

UCLASS()
class GEMFORGE_API ABasicAttackProjectile : public AProjectileBase
{
	GENERATED_BODY()

public:
	ABasicAttackProjectile();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<UStaticMeshComponent> ProjectileMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<UNiagaraComponent> ProjectileVFX;
};
