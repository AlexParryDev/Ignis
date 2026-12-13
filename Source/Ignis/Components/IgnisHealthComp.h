// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IgnisHealthComp.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, NewHealth, float, OldHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDied);

USTRUCT(BlueprintType)
struct FIgnisAttributeSet
{
	GENERATED_BODY()
	
	FIgnisAttributeSet()
		: Health(100.0f) {}
	
	UPROPERTY(BlueprintReadOnly)
	float Health;
};

UCLASS(ClassGroup = (Ignis), meta = (BlueprintSpawnableComponent))
class IGNIS_API UIgnisHealthComp : public UActorComponent
{
	GENERATED_BODY()

public:
	UIgnisHealthComp();

	UFUNCTION(BlueprintCallable, Category = "Health")
	void ApplyHealthChange(float ValueChange);

	UPROPERTY(BlueprintAssignable)
	FOnHealthChanged OnHealthChanged;


protected:
	UPROPERTY(BlueprintReadOnly, Category="Attributes")
	FIgnisAttributeSet Attributes;
};