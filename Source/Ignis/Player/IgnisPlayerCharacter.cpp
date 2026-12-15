// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisPlayerCharacter.h"

#include "IgnisProjectile.h"
#include "Camera/CameraComponent.h"
#include "Components/IgnisCharMovComp.h"
#include "Components/IgnisHealthComp.h"
#include "Components/IgnisPowerComp.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

TAutoConsoleVariable<float> CVarProjectileAdjustmentDebugDrawing(TEXT("ignis.projectile.DebugDraw"), 0.0f,
	TEXT("Enable projectile aim adjustment debug rendering. (0 = off, > 0 is duration)"),
	ECVF_Cheat);


AIgnisPlayerCharacter::AIgnisPlayerCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UIgnisCharMovComp>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 700.f;
	SpringArmComp->bUsePawnControlRotation = true;
	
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
	
	FVector SpawnLocation = GetMesh()->GetSocketLocation(WeaponSocketName);
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Instigator = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor*Projectile = GetWorld()->SpawnActor<AActor>(ProjectileClass, SpawnLocation, GetTargetRotation(SpawnLocation), SpawnParams);

	MoveIgnoreActorAdd(Projectile);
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

FRotator AIgnisPlayerCharacter::GetTargetRotation(FVector SpawnLocation)
{
	UWorld* World = GetWorld();
	FVector EyeLocation = CameraComp->GetComponentLocation();
	FRotator EyeRotation = GetControlRotation();

	FVector TraceEnd = EyeLocation + (EyeRotation.Vector() * 5000.0f);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	FVector AdjustTargetLocation;
	FHitResult Hit;
	if (World->LineTraceSingleByChannel(Hit, EyeLocation, TraceEnd, COLLISION_PROJECTILE, QueryParams))
	{
		AdjustTargetLocation = Hit.Location;
	}
	else
	{
		//if trace hits nothing use the trace end 
		AdjustTargetLocation = TraceEnd;
	}

	FRotator SpawnRotation = (AdjustTargetLocation - SpawnLocation).Rotation();
	
	//debug draw projectile traces
#if !UE_BUILD_SHIPPING
	float DebugDrawDuration = CVarProjectileAdjustmentDebugDrawing.GetValueOnGameThread();
	if (DebugDrawDuration > 0.0f)
	{
		// the hit location or trace end
		DrawDebugBox(World, AdjustTargetLocation, FVector(20.0f), FColor::Green, false, DebugDrawDuration);

		// adjustment line trace
		DrawDebugLine(World, EyeLocation, TraceEnd, FColor::Green, false, DebugDrawDuration);

		// New projectile path
		DrawDebugLine(World, SpawnLocation,AdjustTargetLocation, FColor::Yellow, false, DebugDrawDuration);

		// the original path of the projectile
		DrawDebugLine(World, SpawnLocation, SpawnLocation + (GetControlRotation().Vector() * 5000.0f), FColor::Purple,
			false, DebugDrawDuration);
	}
#endif
	
	return SpawnRotation;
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



