// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisInteractionComp.h"

#include "Core/IgnisGameTypes.h"
#include "Interfaces/IgnisInteractionInterface.h"
#include "Engine/OverlapResult.h"
#include "Player/IgnisPlayerController.h"

UIgnisInteractionComp::UIgnisInteractionComp()
{
	PrimaryComponentTick.bCanEverTick = true;
	
}

void UIgnisInteractionComp::Interact() const
{
	if (IIgnisInteractionInterface* InteractInterface = Cast<IIgnisInteractionInterface>(SelectedActor))
	{
		InteractInterface->Interact();
	}
}

void UIgnisInteractionComp::BeginPlay()
{
	Super::BeginPlay();
	
}



void UIgnisInteractionComp::TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	const APlayerController* PC = Cast<AIgnisPlayerController>(GetOwner());
	if(PC==nullptr)
	{
		return;
	}
	FVector Center = PC->GetPawn()->GetActorLocation();
	constexpr ECollisionChannel CollisionChannel = COLLISION_INTERACT;
	TArray<FOverlapResult> OverlapResults;
	FCollisionShape CollisionShape;
	CollisionShape.SetSphere(InteractionRadius);
	GetWorld()->OverlapMultiByChannel(OverlapResults, Center, FQuat::Identity, CollisionChannel, CollisionShape);
	DrawDebugSphere(GetWorld(), Center, InteractionRadius, 32.0f, FColor::White);
	
	AActor* BestActor = nullptr;
	float HighestDotResult = -1.0f;
	for (FOverlapResult& Overlap : OverlapResults)
	{
		if (!IsValid(Overlap.GetActor()))
		{
			continue;
		}
		FVector OverlapLocation = Overlap.GetActor()->GetActorLocation();
		DrawDebugBox(GetWorld(), OverlapLocation, FVector(50.0f), FColor::Red);
		FVector OverlapDirection = (OverlapLocation-Center).GetSafeNormal();
		float DotResult = FVector::DotProduct(OverlapDirection, PC->GetControlRotation().Vector());
		FString DebugString = FString::Printf(TEXT("DotResult: %f"), DotResult);
		DrawDebugString(GetWorld(), OverlapLocation, DebugString);
		
		if (DotResult > HighestDotResult)
		{
			BestActor = Overlap.GetActor();
			HighestDotResult = DotResult;
		}
	}
	SelectedActor = BestActor;
	if (BestActor)
	{	
		DrawDebugBox(GetWorld(), BestActor->GetActorLocation(), FVector(50.0f), FColor::Green);
	}
}

