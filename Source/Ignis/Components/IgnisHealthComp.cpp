// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisHealthComp.h"

UIgnisHealthComp::UIgnisHealthComp()
{
	PrimaryComponentTick.bCanEverTick = false; // nothing to update each frame
}

void UIgnisHealthComp::ApplyHealthChange(float ValueChange)
{
	float OldHealth = Attributes.Health;
	float MaxHealth = GetDefault<UIgnisHealthComp>()->Attributes.Health;
	Attributes.Health = FMath::Clamp(Attributes.Health + ValueChange, 0.0f, MaxHealth);
	
	if (!FMath::IsNearlyEqual(OldHealth, Attributes.Health))
	{
		OnHealthChanged.Broadcast(Attributes.Health, OldHealth);//only broadcast if there is a change between old health and new health
		UE_LOG(LogTemp, Log, TEXT("New Health: %f, Max Health: %f"), Attributes.Health, MaxHealth);
	}
}

