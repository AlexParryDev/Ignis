// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "GameFramework/Character.h"
#include "IgnisPlayerCharacter.generated.h"

class AIgnisProjectile;
class UIgnisPowerComp;
class UIgnisHealthComp;
struct FInputActionValue;
class UInputAction;
class UCameraComponent;
class USpringArmComponent;
struct FInputActionInstance;
class UIgnisCharMovComp;

UCLASS()
class IGNIS_API AIgnisPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIgnisPlayerCharacter(const FObjectInitializer& ObjectInitializer);
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator,AActor* DamageCauser) override;
	virtual void PostInitializeComponents() override;

	// Called by the PlayerController
	void Move(const FVector2D& Input);
	void Look(const FVector2D& Input);
	void StartRun();
	void StopRun();
	void ShootProjectile();
	UIgnisCharMovComp* GetIgnisCharMovComp() const;
	
	protected:
	UPROPERTY(VisibleAnywhere, Category = "Component")
	TObjectPtr<UCameraComponent> CameraComp;
	UPROPERTY(VisibleAnywhere, Category = "Component")
	TObjectPtr<USpringArmComponent> SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Component")
	TObjectPtr<UIgnisHealthComp> HealthComp;
	UPROPERTY(VisibleAnywhere, Category = "Component")
	TObjectPtr<UIgnisPowerComp> PowerComp;
	
	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputAction> Input_Move;
	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputAction> Input_Look;
	
	UPROPERTY(EditDefaultsOnly, Category="Anim")
	TObjectPtr<UAnimMontage> DeathMontage;
	UPROPERTY(EditDefaultsOnly, Category="Death")
	TObjectPtr<UAnimMontage> InteractMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<AIgnisProjectile> ProjectileClass;
	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	FName WeaponSocketName = TEXT("WeaponRSocket");
	bool CanShootProjectile() const;
	FRotator GetTargetRotation(FVector SpawnLocation);
	
	UFUNCTION()
	void OnHealthChanged(float NewHealth, float OldHealth);
	
};
