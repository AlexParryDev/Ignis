// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interfaces/IgnisInteractionInterface.h"
#include "GameFramework/Actor.h"
#include "IgnisItemChest.generated.h"

class UStaticMeshComponent;

UCLASS()
class IGNIS_API AIgnisItemChest : public AActor, public IIgnisInteractionInterface
{
	GENERATED_BODY()

public:
	AIgnisItemChest();
	virtual void Tick(float DeltaTime) override;
	void Interact();

protected:
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> BaseMeshComponent;
	
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> LidMeshComponent;

	UPROPERTY(EditAnywhere, Category="Animation")
	float AnimationSpeed = 50.0f;

	UPROPERTY(EditAnywhere, Category="Animation")
	float AnimationTargetPitch = 120.f;

	UPROPERTY(VisibleDefaultsOnly, Category="Animation")
	float CurrentAnimationPitch = 0.0f;
};
