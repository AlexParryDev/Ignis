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

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealth() const
	{
		return Attributes.Health;
	}

	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsDead() const
	{
		return Attributes.Health <= 0.f;
	}

	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsFullHealth() const
	{
		return FMath::IsNearlyEqual(Attributes.Health, MaxHealth);
	}
	
	UPROPERTY(BlueprintAssignable)
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable)
	FOnDied OnDied;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float MaxHealth = 100.f;
	
	UPROPERTY(BlueprintReadOnly, Category="Attributes")
	FIgnisAttributeSet Attributes;
};