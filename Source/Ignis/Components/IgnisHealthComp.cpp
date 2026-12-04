// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisHealthComp.h"

UIgnisHealthComp::UIgnisHealthComp()
{
	PrimaryComponentTick.bCanEverTick = false; // nothing to update each frame
}

void UIgnisHealthComp::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	if (AActor* Owner = GetOwner())
	{
		Owner->OnTakeAnyDamage.AddDynamic(this, &UIgnisHealthComp::Damage);
	}
}

void UIgnisHealthComp::Heal(float Amount)
{
	if (IsDead() || Amount <= 0.f)
	{
		return;
	}
	Health = FMath::Clamp(Health + Amount, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(Health, MaxHealth);
	UE_LOG(LogTemp, Log, TEXT("Heal-New Health: %f"), Health);
}

void UIgnisHealthComp::Damage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,AController* InstigatedBy, AActor* DamageCauser)
{
	if (IsDead() || Damage <= 0.f)
	{
		return;
	}
	Health = FMath::Clamp(Health - Damage, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(Health, MaxHealth);

	if (IsDead())
	{
		OnDied.Broadcast();
	}
	UE_LOG(LogTemp, Log, TEXT("Damage-New Health: %f"), Health);
}

