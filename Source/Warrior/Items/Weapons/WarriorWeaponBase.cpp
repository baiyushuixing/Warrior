// Copyright Epic Games, Inc. All Rights Reserved.

#include "Items/Weapons/WarriorWeaponBase.h"
#include "Components/BoxComponent.h"

AWarriorWeaponBase::AWarriorWeaponBase()
{
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponMesh);

	WeaponCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponCollision"));
	WeaponCollision->SetupAttachment(WeaponMesh);
	WeaponCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

FVector AWarriorWeaponBase::GetWeaponSocketLocation(FName SocketName) const
{
	return WeaponMesh ? WeaponMesh->GetSocketLocation(SocketName) : GetActorLocation();
}

void AWarriorWeaponBase::SetWeaponCollisionEnabled(bool bEnabled)
{
	if (WeaponCollision)
	{
		WeaponCollision->SetCollisionEnabled(
		    bEnabled ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	}
}
