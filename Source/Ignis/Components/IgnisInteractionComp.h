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
	virtual void BeginPlay() override;
	void Interact() const;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	float InteractionRadius = 300.f;
	UPROPERTY()
	TObjectPtr<AActor> SelectedActor;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	
};
