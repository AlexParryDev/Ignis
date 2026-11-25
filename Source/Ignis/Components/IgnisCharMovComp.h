// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "IgnisCharMovComp.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class IGNIS_API UIgnisCharMovComp : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UIgnisCharMovComp();

	virtual float GetMaxSpeed() const override;
	virtual bool CanAttemptJump() const override;

	void SetRunning(bool bNewRunning)
	{
		bWantsToRun = bNewRunning;
	}
	bool IsRunning() const
	{
		return bWantsToRun;
	}
	
	void SetMovementLocked(bool bLocked)
	{
		bMovementLocked = bLocked;
	}
	bool IsMovementLocked() const
	{
		return bMovementLocked;
	}

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeed = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float RunSpeed = 700.f;

private:
	bool bWantsToRun = false;
	bool bMovementLocked = false;
};
