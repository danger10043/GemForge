#pragma once

#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "MainPlayer.generated.h"

class UAbilitySystemComponent;
class UCameraComponent;
class UGameplayAbility;
class UPlayerAttributeSet;
class USpringArmComponent;
struct FOnAttributeChangeData;

UCLASS()
class GEMFORGE_API AMainPlayer : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AMainPlayer();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintPure, Category = "Combat")
	FVector GetAimDirection() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool TryActivateBasicAttack();

protected:
	virtual void BeginPlay() override;
	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	void MoveForward(float Value);
	void MoveRight(float Value);
	void UpdateCursorFacing();
	void OnMoveSpeedChanged(const FOnAttributeChangeData& Change);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> TopDownCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UAbilitySystemComponent> AbilitySystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UPlayerAttributeSet> PlayerAttributes;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<UGameplayAbility> BasicAttackAbility;
};
