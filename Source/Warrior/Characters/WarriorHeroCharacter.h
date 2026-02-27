// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/WarriorCharacterBase.h"
#include "WarriorHeroCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

/**
 * Player-controlled hero character.
 *
 * Uses Enhanced Input for movement, camera, interaction, and combat.
 * GAS is initialised against the Warrior PlayerState so that abilities
 * persist across respawns.
 */
UCLASS()
class WARRIOR_API AWarriorHeroCharacter : public AWarriorCharacterBase
{
	GENERATED_BODY()

public:
	AWarriorHeroCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PossessedBy(AController* NewController) override;

	// ── Camera ───────────────────────────────────────────────────────────────

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Warrior|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Warrior|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	// ── Enhanced Input ───────────────────────────────────────────────────────

	/** Mapping context applied at begin-play (movement, camera, combat actions). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|Input")
	TObjectPtr<UInputAction> JumpAction;

	/** Light attack — begins or continues a combo chain. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|Input")
	TObjectPtr<UInputAction> LightAttackAction;

	/** Heavy attack — breaks combos or launches a charged strike. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|Input")
	TObjectPtr<UInputAction> HeavyAttackAction;

	/** Dodge / roll — activates i-frames; perfect dodge if timed vs. an attack. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|Input")
	TObjectPtr<UInputAction> DodgeAction;

	/** Parry — activates the parry window; perfect parry collapses enemy posture. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|Input")
	TObjectPtr<UInputAction> ParryAction;

private:
	void Input_Move(const FInputActionValue& Value);
	void Input_Look(const FInputActionValue& Value);
	void Input_LightAttack();
	void Input_HeavyAttack();
	void Input_Dodge();
	void Input_Parry();
};
