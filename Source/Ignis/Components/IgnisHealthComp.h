// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IgnisHealthComp.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, NewHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDied);

UCLASS(ClassGroup = (Ignis), meta = (BlueprintSpawnableComponent))
class IGNIS_API UIgnisHealthComp : public UActorComponent
{
	GENERATED_BODY()

public:
	UIgnisHealthComp();

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Damage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,AController* InstigatedBy, AActor* DamageCauser);

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealth() const
	{
		return Health;
	}

	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsDead() const
	{
		return Health <= 0.f;
	}

	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsFullHealth() const
	{
		return FMath::IsNearlyEqual(Health, MaxHealth);
	}
	
	UPROPERTY(BlueprintAssignable)
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable)
	FOnDied OnDied;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float MaxHealth = 100.f;
	
	float Health = 0.f;
};