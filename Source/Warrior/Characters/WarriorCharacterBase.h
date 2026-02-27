// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interfaces/WarriorCombatInterface.h"
#include "WarriorCharacterBase.generated.h"

class UWarriorAbilitySystemComponent;
class UWarriorAttributeSet;
class UWarriorCombatComponent;

/**
 * Shared base for hero and enemy characters.
 * Owns the Gameplay Ability System component and the combat component.
 * Subclasses decide how GAS is initialised (hero: in PlayerState; enemy: here).
 */
UCLASS(Abstract)
class WARRIOR_API AWarriorCharacterBase : public ACharacter,
                                          public IAbilitySystemInterface,
                                          public IWarriorCombatInterface
{
	GENERATED_BODY()

public:
	AWarriorCharacterBase();

	//~ IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	//~ IWarriorCombatInterface
	virtual APawn* GetCombatPawn() override;
	virtual void HandleHitReact_Implementation(AActor* HitInstigator) override;
	virtual bool IsAlive_Implementation() const override;

protected:
	virtual void BeginPlay() override;

	/** Combat component — manages hit detection, combo state, weapon sockets. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Warrior|Combat")
	TObjectPtr<UWarriorCombatComponent> CombatComponent;

	/** GAS ability system component (hero stores it in PlayerState; enemy owns it here). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Warrior|Ability")
	TObjectPtr<UWarriorAbilitySystemComponent> AbilitySystemComponent;

	/** Attribute set — health, stamina, resolve, etc. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Warrior|Ability")
	TObjectPtr<UWarriorAttributeSet> AttributeSet;
};
