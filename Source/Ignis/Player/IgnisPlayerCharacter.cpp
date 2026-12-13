// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisPlayerCharacter.h"

#include "IgnisProjectile.h"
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

void AIgnisPlayerCharacter::ShootProjectile()
{
	if (!CanShootProjectile() || !ProjectileClass)
	{
		return;
	}

	// Spawn at the weapon socket
	FVector SpawnLocation;
	if (GetMesh()->DoesSocketExist(WeaponSocketName))
	{
		SpawnLocation = GetMesh()->GetSocketLocation(WeaponSocketName);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Socket %s not found"), *WeaponSocketName.ToString());
	}

	const FVector Direction = (GetAimPoint() - SpawnLocation).GetSafeNormal();

	// Turn the character to face the shot
	SetActorRotation(FRotator(0.f, Direction.Rotation().Yaw, 0.f));

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this; 
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	GetWorld()->SpawnActor<AIgnisProjectile>(ProjectileClass, SpawnLocation, Direction.Rotation(), SpawnParams);
}

UIgnisCharMovComp* AIgnisPlayerCharacter::GetIgnisCharMovComp() const
{
	return Cast<UIgnisCharMovComp>(GetCharacterMovement());
}

bool AIgnisPlayerCharacter::CanShootProjectile() const
{
	//to do: Shooting a projectile later requires power up where this will be used. temporarily it's not used properly
	return true;
}

FVector AIgnisPlayerCharacter::GetAimPoint() const
{
	return FVector::ZeroVector;
}

void AIgnisPlayerCharacter::OnHealthChanged(float NewHealth, float OldHealth)
{
	if (FMath::IsNearlyZero(NewHealth))
	{
		//if dead then stop movement and play dead animation
		//todo - disable input on player controller
		GetMovementComponent()->StopMovementImmediately();
		PlayAnimMontage(DeathMontage);
	}
}

void AIgnisPlayerCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	HealthComp->OnHealthChanged.AddDynamic(this, &AIgnisPlayerCharacter::OnHealthChanged);
}



