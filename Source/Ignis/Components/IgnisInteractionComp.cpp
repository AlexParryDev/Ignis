// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisInteractionComp.h"

#include "Core/IgnisGameTypes.h"
#include "Interfaces/IgnisInteractionInterface.h"
#include "Engine/OverlapResult.h"
#include "Player/IgnisPlayerController.h"

TAutoConsoleVariable<bool> CVarInteractionDebugDrawing(TEXT("ignis.interaction.DebugDraw"), false,
	TEXT("Enable interaction component debug rendering. (0 = off, 1 = enabled)"),
	ECVF_Cheat);

UIgnisInteractionComp::UIgnisInteractionComp()
{
	PrimaryComponentTick.bCanEverTick = true;
	
}

void UIgnisInteractionComp::Interact() const
{
	if (SelectedActor)
	{
		IIgnisInteractionInterface::Execute_Interact(SelectedActor);
	}
}

void UIgnisInteractionComp::TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	//finds best actor to interact with
	const APlayerController* PC = Cast<AIgnisPlayerController>(GetOwner());
	if (!PC || !PC->GetPawn())
	{
		return;
	}
	FVector Center = PC->GetPawn()->GetActorLocation();
	constexpr ECollisionChannel CollisionChannel = COLLISION_INTERACT;
	TArray<FOverlapResult> OverlapResults;
	FCollisionShape CollisionShape;
	CollisionShape.SetSphere(InteractionRadius);
	GetWorld()->OverlapMultiByChannel(OverlapResults, Center, FQuat::Identity, CollisionChannel, CollisionShape);
	
	AActor* BestActor = nullptr;
	float HighestDotResult = -1.0f;
	bool bEnabledDebugDraw = CVarInteractionDebugDrawing.GetValueOnGameThread();
	for (FOverlapResult& Overlap : OverlapResults)
	{
		if (!IsValid(Overlap.GetActor()))
		{
			continue;
		}
		FVector OverlapLocation = Overlap.GetActor()->GetActorLocation();
		FVector OverlapDirection = (OverlapLocation-Center).GetSafeNormal();
		float DotResult = FVector::DotProduct(OverlapDirection, PC->GetControlRotation().Vector());
		
		if (DotResult > HighestDotResult)
		{
			BestActor = Overlap.GetActor();
			HighestDotResult = DotResult;
		}
		if (bEnabledDebugDraw)
		{
			DrawDebugBox(GetWorld(), OverlapLocation, FVector(50.0f), FColor::Red);
			FString DebugString = FString::Printf(TEXT("Dot: %f"), DotResult);
			DrawDebugString(GetWorld(), OverlapLocation, DebugString, nullptr, FColor::White, 0.0f, true);
		}
	}
	SelectedActor = BestActor;
	if (bEnabledDebugDraw)
	{
		if (BestActor)
		{		
			DrawDebugBox(GetWorld(), BestActor->GetActorLocation(), FVector(60.0f), FColor::Green);
		}
		DrawDebugSphere(GetWorld(), Center, InteractionRadius, 32, FColor::White);
	}
}

