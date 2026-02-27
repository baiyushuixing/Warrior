// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "WarriorAttributeSet.generated.h"

// Convenience macro — generates getter, setter, and initter for each attribute.
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * Core attribute set shared by hero and enemy characters.
 *
 * Health     — current / max hit-points; reaching 0 triggers death.
 * Stamina    — consumed by dodges, heavy attacks, and special moves.
 * Resolve    — fills as the player lands hits; spent on finishing moves.
 */
UCLASS()
class WARRIOR_API UWarriorAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UWarriorAttributeSet();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ── Health ───────────────────────────────────────────────────────────────

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentHealth, Category = "Warrior|Attributes")
	FGameplayAttributeData CurrentHealth;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, CurrentHealth)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Warrior|Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, MaxHealth)

	// ── Stamina ──────────────────────────────────────────────────────────────

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentStamina, Category = "Warrior|Attributes")
	FGameplayAttributeData CurrentStamina;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, CurrentStamina)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxStamina, Category = "Warrior|Attributes")
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, MaxStamina)

	// ── Resolve ──────────────────────────────────────────────────────────────

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentResolve, Category = "Warrior|Attributes")
	FGameplayAttributeData CurrentResolve;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, CurrentResolve)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxResolve, Category = "Warrior|Attributes")
	FGameplayAttributeData MaxResolve;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, MaxResolve)

	// ── Convenience accessor used by IWarriorCombatInterface::IsAlive ────────

	float GetHealth() const { return GetCurrentHealth(); }

protected:
	UFUNCTION()
	virtual void OnRep_CurrentHealth(const FGameplayAttributeData& OldCurrentHealth);

	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);

	UFUNCTION()
	virtual void OnRep_CurrentStamina(const FGameplayAttributeData& OldCurrentStamina);

	UFUNCTION()
	virtual void OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina);

	UFUNCTION()
	virtual void OnRep_CurrentResolve(const FGameplayAttributeData& OldCurrentResolve);

	UFUNCTION()
	virtual void OnRep_MaxResolve(const FGameplayAttributeData& OldMaxResolve);

	/** Called after any attribute change — clamps values to valid ranges. */
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
};
