// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/WarriorCombatComponent.h"
#include "Items/Weapons/WarriorWeaponBase.h"
#include "Interfaces/WarriorCombatInterface.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "DrawDebugHelpers.h"

UWarriorCombatComponent::UWarriorCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// ── Weapon ────────────────────────────────────────────────────────────────────

void UWarriorCombatComponent::EquipWeapon(AWarriorWeaponBase* InWeapon, FName AttachSocket)
{
	if (!InWeapon || !GetOwner()) { return; }

	EquippedWeapon = InWeapon;
	EquippedWeapon->AttachToComponent(
	    GetOwner()->FindComponentByClass<USkeletalMeshComponent>(),
	    FAttachmentTransformRules::SnapToTargetNotIncludingScale,
	    AttachSocket);
}

// ── Combo ──────────────────────────────────────────────────────────────────────

void UWarriorCombatComponent::OpenComboWindow(int32 ComboIndex)
{
	CurrentComboIndex = ComboIndex;
	bComboWindowOpen  = true;
	bHasBufferedCombo = false;
	HitActorsThisSwing.Reset();

	OnComboWindowOpened.Broadcast(ComboIndex);
}

void UWarriorCombatComponent::CloseComboWindow()
{
	bComboWindowOpen = false;
	OnComboWindowClosed.Broadcast();
}

void UWarriorCombatComponent::BufferComboInput()
{
	if (bComboWindowOpen)
	{
		bHasBufferedCombo = true;
	}
}

// ── Hit Detection ─────────────────────────────────────────────────────────────

void UWarriorCombatComponent::PerformHitDetection(const FWarriorCombatInfo& CombatInfo)
{
	if (!EquippedWeapon) { return; }

	const FVector TraceStart = EquippedWeapon->GetWeaponSocketLocation(CombatInfo.WeaponStartSocket);
	const FVector TraceEnd   = EquippedWeapon->GetWeaponSocketLocation(CombatInfo.WeaponEndSocket);

	TArray<FHitResult> HitResults;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetOwner());
	Params.AddIgnoredActors(HitActorsThisSwing);

	const bool bHit = GetWorld()->SweepMultiByChannel(
	    HitResults,
	    TraceStart, TraceEnd,
	    FQuat::Identity,
	    ECC_Pawn,
	    FCollisionShape::MakeSphere(20.f),
	    Params);

#if WITH_EDITOR
	DrawDebugLine(GetWorld(), TraceStart, TraceEnd, bHit ? FColor::Red : FColor::Green, false, 1.f, 0, 2.f);
#endif

	for (const FHitResult& Hit : HitResults)
	{
		AActor* HitActor = Hit.GetActor();
		if (!HitActor || HitActorsThisSwing.Contains(HitActor)) { continue; }

		IWarriorCombatInterface* CombatInterface = Cast<IWarriorCombatInterface>(HitActor);
		if (!CombatInterface || !CombatInterface->IsAlive_Implementation()) { continue; }

		HitActorsThisSwing.Add(HitActor);

		// Fire a GAS gameplay event so the target's hit-react ability triggers.
		// Tag is cached statically to avoid repeated string parsing per hit.
		static const FGameplayTag HitReactTag = FGameplayTag::RequestGameplayTag(FName("Event.HitReact"));
		FGameplayEventData EventData;
		EventData.Instigator     = GetOwner();
		EventData.Target         = HitActor;
		EventData.EventMagnitude = CombatInfo.DamageMultiplier;
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(HitActor, HitReactTag, EventData);
	}
}

// ── Parry Window ──────────────────────────────────────────────────────────────

void UWarriorCombatComponent::OpenParryWindow()  { bParryWindowOpen = true;  }
void UWarriorCombatComponent::CloseParryWindow() { bParryWindowOpen = false; }

// ── Dodge Window ──────────────────────────────────────────────────────────────

void UWarriorCombatComponent::OpenDodgeWindow()  { bDodgeWindowOpen = true;  }
void UWarriorCombatComponent::CloseDodgeWindow() { bDodgeWindowOpen = false; }
