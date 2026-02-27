// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WarriorWeaponBase.generated.h"

/**
 * Base class for all equippable weapon actors.
 *
 * Provides a skeletal mesh with configurable hit-detection sockets and a
 * collision box that can be toggled per-swing.  Derive Blueprint subclasses
 * (e.g. BP_Katana, BP_Axe) and configure the mesh and sockets there.
 */
UCLASS(Abstract)
class WARRIOR_API AWarriorWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	AWarriorWeaponBase();

	/** Returns the world-space position of a named socket on the weapon mesh. */
	UFUNCTION(BlueprintPure, Category = "Warrior|Weapon")
	FVector GetWeaponSocketLocation(FName SocketName) const;

	/** Enable or disable the weapon's damage-collision box. */
	UFUNCTION(BlueprintCallable, Category = "Warrior|Weapon")
	void SetWeaponCollisionEnabled(bool bEnabled);

protected:
	/** Renderable mesh — assign your weapon skeletal mesh in BP subclasses. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Warrior|Weapon")
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;

	/** Hit-box; enabled only while an attack animation is executing. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Warrior|Weapon")
	TObjectPtr<class UBoxComponent> WeaponCollision;
};
