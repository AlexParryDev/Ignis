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
}

void UIgnisHealthComp::Heal(float Amount)
{
	if (IsDead() || Amount <= 0.f)
	{
		return;
	}
	Health = FMath::Clamp(Health + Amount, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(Health, MaxHealth);
}

void UIgnisHealthComp::TakeDamage(float Amount)
{
	if (IsDead() || Amount <= 0.f)
	{
		return;
	}
	Health = FMath::Clamp(Health - Amount, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(Health, MaxHealth);

	if (IsDead())
	{
		OnDied.Broadcast();
	}
}

