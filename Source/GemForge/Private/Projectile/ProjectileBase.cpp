#include "Projectile/ProjectileBase.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

AProjectileBase::AProjectileBase()
{
	InitialLifeSpan = 3.0f;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	SetRootComponent(CollisionSphere);
	CollisionSphere->InitSphereRadius(10.0f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionSphere->SetGenerateOverlapEvents(true);
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &AProjectileBase::OnTargetOverlap);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->SetUpdatedComponent(CollisionSphere);
	ProjectileMovement->Velocity = FVector::ForwardVector;
	ProjectileMovement->InitialSpeed = 1800.0f;
	ProjectileMovement->MaxSpeed = 1800.0f;
	ProjectileMovement->ProjectileGravityScale = 0.0f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->OnProjectileStop.AddDynamic(this, &AProjectileBase::OnProjectileStopped);
}

void AProjectileBase::InitializeImpactEffect(const FGameplayEffectSpecHandle& EffectSpec)
{
	ImpactEffect = EffectSpec;
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();

	CollisionSphere->IgnoreActorWhenMoving(GetOwner(), true);
	CollisionSphere->IgnoreActorWhenMoving(GetInstigator(), true);
}

void AProjectileBase::OnTargetOverlap(UPrimitiveComponent* Component, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority() || bImpactConsumed || !OtherActor
		|| OtherActor == GetOwner() || OtherActor == GetInstigator() || !ImpactEffect.IsValid())
	{
		return;
	}

	if (UAbilitySystemComponent* Target = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OtherActor, true))
	{
		bImpactConsumed = true;
		Target->ApplyGameplayEffectSpecToSelf(*ImpactEffect.Data.Get());
		Destroy();
	}
}

void AProjectileBase::OnProjectileStopped(const FHitResult& Hit)
{
	Destroy();
}
