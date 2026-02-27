// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WarriorTypes/WarriorTypes.h"
#include "WarriorCombatComponent.generated.h"

class AWarriorWeaponBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboWindowOpenedSignature,  int32, ComboIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(          FOnComboWindowClosedSignature);

/**
 * Manages all combat-related state for a character:
 *
 *  - Equipped weapon reference
 *  - Combo chain state (current index, buffered next input)
 *  - Hit detection (sweep / overlap traces along weapon sockets)
 *  - Parry and dodge timing windows
 *
 * Attach to AWarriorCharacterBase. Drive it from Gameplay Abilities and
 * Animation Notify States.
 */
UCLASS(ClassGroup = (Warrior), meta = (BlueprintSpawnableComponent))
class WARRIOR_API UWarriorCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWarriorCombatComponent();

	// ── Weapon ───────────────────────────────────────────────────────────────

	/** Attach an already-spawned weapon actor to the owner's hand socket. */
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void EquipWeapon(AWarriorWeaponBase* InWeapon, FName AttachSocket);

	UFUNCTION(BlueprintPure, Category = "Warrior|Combat")
	AWarriorWeaponBase* GetEquippedWeapon() const { return EquippedWeapon; }

	// ── Combo ────────────────────────────────────────────────────────────────

	/** Call from an Animation Notify to open the next-hit window. */
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void OpenComboWindow(int32 ComboIndex);

	/** Call from an Animation Notify when the window closes. */
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void CloseComboWindow();

	/** Buffer a follow-up attack while inside an open combo window. */
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void BufferComboInput();

	/** Returns true if an attack was buffered during the current window. */
	UFUNCTION(BlueprintPure, Category = "Warrior|Combat")
	bool HasBufferedCombo() const { return bHasBufferedCombo; }

	// ── Hit Detection ────────────────────────────────────────────────────────

	/**
	 * Performs a sphere sweep from WeaponStart to WeaponEnd socket positions.
	 * Applies a GAS gameplay event to each hit actor that implements
	 * IWarriorCombatInterface::IsAlive().
	 */
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void PerformHitDetection(const FWarriorCombatInfo& CombatInfo);

	// ── Parry Window ─────────────────────────────────────────────────────────

	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void OpenParryWindow();

	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void CloseParryWindow();

	UFUNCTION(BlueprintPure, Category = "Warrior|Combat")
	bool IsParryWindowOpen() const { return bParryWindowOpen; }

	// ── Dodge / Perfect-Dodge Window ─────────────────────────────────────────

	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void OpenDodgeWindow();

	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void CloseDodgeWindow();

	UFUNCTION(BlueprintPure, Category = "Warrior|Combat")
	bool IsDodgeWindowOpen() const { return bDodgeWindowOpen; }

	// ── Delegates ────────────────────────────────────────────────────────────

	UPROPERTY(BlueprintAssignable, Category = "Warrior|Combat")
	FOnComboWindowOpenedSignature OnComboWindowOpened;

	UPROPERTY(BlueprintAssignable, Category = "Warrior|Combat")
	FOnComboWindowClosedSignature OnComboWindowClosed;

private:
	UPROPERTY()
	TObjectPtr<AWarriorWeaponBase> EquippedWeapon;

	int32 CurrentComboIndex    = 0;
	bool  bComboWindowOpen     = false;
	bool  bHasBufferedCombo    = false;
	bool  bParryWindowOpen     = false;
	bool  bDodgeWindowOpen     = false;

	/** Actors already hit in the current swing — prevents double-hits. */
	TArray<AActor*> HitActorsThisSwing;
};
