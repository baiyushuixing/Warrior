// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/WarriorHeroCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

AWarriorHeroCharacter::AWarriorHeroCharacter()
{
	// Spring arm (camera boom)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength        = 400.f;
	CameraBoom->bUsePawnControlRotation = true;

	// Follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Orient character to movement direction; camera rotates independently.
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
}

void AWarriorHeroCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AWarriorHeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}

void AWarriorHeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	EnhancedInput->BindAction(MoveAction,        ETriggerEvent::Triggered, this, &AWarriorHeroCharacter::Input_Move);
	EnhancedInput->BindAction(LookAction,        ETriggerEvent::Triggered, this, &AWarriorHeroCharacter::Input_Look);
	EnhancedInput->BindAction(JumpAction,        ETriggerEvent::Started,   this, &ACharacter::Jump);
	EnhancedInput->BindAction(JumpAction,        ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	EnhancedInput->BindAction(LightAttackAction, ETriggerEvent::Started,   this, &AWarriorHeroCharacter::Input_LightAttack);
	EnhancedInput->BindAction(HeavyAttackAction, ETriggerEvent::Started,   this, &AWarriorHeroCharacter::Input_HeavyAttack);
	EnhancedInput->BindAction(DodgeAction,       ETriggerEvent::Started,   this, &AWarriorHeroCharacter::Input_Dodge);
	EnhancedInput->BindAction(ParryAction,       ETriggerEvent::Started,   this, &AWarriorHeroCharacter::Input_Parry);
}

void AWarriorHeroCharacter::Input_Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller)
	{
		const FRotator Rotation    = Controller->GetControlRotation();
		const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);
		const FVector  ForwardDir  = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector  RightDir    = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDir, MovementVector.Y);
		AddMovementInput(RightDir,   MovementVector.X);
	}
}

void AWarriorHeroCharacter::Input_Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void AWarriorHeroCharacter::Input_LightAttack()
{
	// Activating a GAS ability by tag is handled in the ability itself.
	// The combat component's combo state machine will be triggered from the ability.
}

void AWarriorHeroCharacter::Input_HeavyAttack()
{
}

void AWarriorHeroCharacter::Input_Dodge()
{
}

void AWarriorHeroCharacter::Input_Parry()
{
}
