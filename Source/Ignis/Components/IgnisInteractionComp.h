// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IgnisInteractionComp.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class IGNIS_API UIgnisInteractionComp : public UActorComponent
{
	GENERATED_BODY()

public:
	UIgnisInteractionComp();
	void Interact() const;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	float InteractionRadius = 300.f;
	UPROPERTY(EditDefaultsOnly, Category="Interaction")
	float DistanceToWeightScale = 2.0f;
	UPROPERTY(EditDefaultsOnly, Category="Interaction")
	float DirectionWeightScale = 1.0f;
	UPROPERTY()
	TObjectPtr<AActor> SelectedActor;

	
};
