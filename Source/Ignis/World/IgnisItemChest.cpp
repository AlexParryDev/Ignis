// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisItemChest.h"


AIgnisItemChest::AIgnisItemChest()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	BaseMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BasMeshComp"));
	RootComponent = BaseMeshComponent;
	BaseMeshComponent->SetCollisionProfileName("Interact");

	LidMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LidMeshComp"));
	LidMeshComponent->SetupAttachment(BaseMeshComponent);
	LidMeshComponent->SetCollisionProfileName("NoCollision");
}




void AIgnisItemChest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CurrentAnimationPitch = FMath::FInterpConstantTo(CurrentAnimationPitch, AnimationTargetPitch, DeltaTime, AnimationSpeed);
	LidMeshComponent->SetRelativeRotation(FRotator(CurrentAnimationPitch, 0.0f, 0.0f));

	if (FMath::IsNearlyEqual(CurrentAnimationPitch, AnimationTargetPitch))
	{
		SetActorTickEnabled(false);
	}
}

void AIgnisItemChest::Interact()
{
	SetActorTickEnabled(true);
}

