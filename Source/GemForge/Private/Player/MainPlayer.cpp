#include "Player/MainPlayer.h"

#include "Abilities/GameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/PlayerAttributeSet.h"
#include "Projectile/BasicAttackAbility.h"

AMainPlayer::AMainPlayer()
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = false;

	CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
	CameraArm->SetupAttachment(GetRootComponent());
	CameraArm->SetUsingAbsoluteRotation(true);
	CameraArm->SetRelativeRotation(FRotator(-65.0, 0.0, 0.0));
	CameraArm->TargetArmLength = 900.0f;
	CameraArm->bDoCollisionTest = false;

	TopDownCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCamera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);

	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
	PlayerAttributes = CreateDefaultSubobject<UPlayerAttributeSet>(TEXT("PlayerAttributes"));
	BasicAttackAbility = UBasicAttackAbility::StaticClass();
}

void AMainPlayer::BeginPlay()
{
	Super::BeginPlay();

	AbilitySystem->InitAbilityActorInfo(this, this);
	AbilitySystem->GetGameplayAttributeValueChangeDelegate(UPlayerAttributeSet::GetMoveSpeedAttribute())
		.AddUObject(this, &AMainPlayer::OnMoveSpeedChanged);
	GetCharacterMovement()->MaxWalkSpeed = PlayerAttributes->GetMoveSpeed();

	if (HasAuthority() && BasicAttackAbility)
	{
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(BasicAttackAbility, 1));
	}
}

void AMainPlayer::PawnClientRestart()
{
	Super::PawnClientRestart();

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		PlayerController->SetShowMouseCursor(true);
	}
}

void AMainPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("MainPlayerMoveForward"), this, &AMainPlayer::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MainPlayerMoveRight"), this, &AMainPlayer::MoveRight);
}

void AMainPlayer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (IsLocallyControlled())
	{
		UpdateCursorFacing();
	}
}

UAbilitySystemComponent* AMainPlayer::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

FVector AMainPlayer::GetAimDirection() const
{
	return GetActorForwardVector();
}

bool AMainPlayer::TryActivateBasicAttack()
{
	if (!BasicAttackAbility || PlayerAttributes->GetHealth() <= 0.0f)
	{
		return false;
	}

	if (IsLocallyControlled())
	{
		UpdateCursorFacing();
	}

	return AbilitySystem->TryActivateAbilityByClass(BasicAttackAbility);
}

void AMainPlayer::MoveForward(float Value)
{
	const FRotator CameraYaw(0.0, CameraArm->GetComponentRotation().Yaw, 0.0);
	AddMovementInput(CameraYaw.Vector(), Value);
}

void AMainPlayer::MoveRight(float Value)
{
	const FRotator CameraYaw(0.0, CameraArm->GetComponentRotation().Yaw, 0.0);
	AddMovementInput(FRotationMatrix(CameraYaw).GetUnitAxis(EAxis::Y), Value);
}

void AMainPlayer::UpdateCursorFacing()
{
	const APlayerController* PlayerController = Cast<APlayerController>(GetController());
	FVector RayOrigin;
	FVector RayDirection;
	if (!PlayerController || !PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection)
		|| FMath::IsNearlyZero(RayDirection.Z))
	{
		return;
	}

	const FVector PlayerLocation = GetActorLocation();
	const double Distance = (PlayerLocation.Z - RayOrigin.Z) / RayDirection.Z;
	if (Distance < 0.0)
	{
		return;
	}

	const FVector AimOffset = RayOrigin + Distance * RayDirection - PlayerLocation;
	if (!AimOffset.IsNearlyZero())
	{
		SetActorRotation(FRotator(0.0, AimOffset.Rotation().Yaw, 0.0));
	}
}

void AMainPlayer::OnMoveSpeedChanged(const FOnAttributeChangeData& Change)
{
	GetCharacterMovement()->MaxWalkSpeed = Change.NewValue;
}
