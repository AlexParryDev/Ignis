// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisHealthComp.h"

UIgnisHealthComp::UIgnisHealthComp()
{
	PrimaryComponentTick.bCanEverTick = false; // nothing to update each frame
}

void UIgnisHealthComp::BeginPlay()
{
	Super::BeginPlay();
}

void UIgnisHealthComp::ApplyHealthChange(float ValueChange)
{
	float OldHealth = Attributes.Health;
	
	Attributes.Health += ValueChange;

	OnHealthChanged.Broadcast(Attributes.Health, OldHealth);

	UE_LOG(LogTemp, Log, TEXT("New Health: %f"), Attributes.Health);
}

