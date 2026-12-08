// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/IgnisCharMovComp.h"
#include "Components/IgnisHealthComp.h"
#include "Components/IgnisPowerComp.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"


AIgnisPlayerCharacter::AIgnisPlayerCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UIgnisCharMovComp>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 700.f;
	SpringArmComp->bUsePawnControlRotation = true;
	SpringArmComp->SetRelativeRotation(FRotator(-45.f, 0.f, 0.f));
	SpringArmComp->bDoCollisionTest = true;
	
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp);
	
	// Camera rotates with the controller, character rotates toward movement
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	
	JumpMaxCount = 1; // potentially change to double jump
	
	HealthComp = CreateDefaultSubobject<UIgnisHealthComp>(TEXT("HealthComp"));
	PowerComp = CreateDefaultSubobject<UIgnisPowerComp>(TEXT("PowerComp"));
}

float AIgnisPlayerCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	
	HealthComp->ApplyHealthChange(-ActualDamage);

	return ActualDamage;
}

void AIgnisPlayerCharacter::Move(const FVector2D& Input)
{
	if (!Controller)
	{
		return;
	}

	// Move to where the camera is facing
	const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, Input.Y);
	AddMovementInput(Right, Input.X);
}

void AIgnisPlayerCharacter::Look(const FVector2D& Input)
{
	AddControllerYawInput(Input.X);
	AddControllerPitchInput(Input.Y);
}

void AIgnisPlayerCharacter::StartRun()
{
	if (UIgnisCharMovComp* MovComp = GetIgnisCharMovComp())
	{
		MovComp->SetRunning(true);
	}
}

void AIgnisPlayerCharacter::StopRun()
{
	if (UIgnisCharMovComp* MovComp = GetIgnisCharMovComp())
	{
		MovComp->SetRunning(false);
	}
}

UIgnisCharMovComp* AIgnisPlayerCharacter::GetIgnisCharMovComp() const
{
	return Cast<UIgnisCharMovComp>(GetCharacterMovement());
}



