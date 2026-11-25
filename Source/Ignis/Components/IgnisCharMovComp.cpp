// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisCharMovComp.h"



UIgnisCharMovComp::UIgnisCharMovComp()
{
	PrimaryComponentTick.bCanEverTick = true;
	
	MaxWalkSpeed = WalkSpeed;
	JumpZVelocity = 650.f;
	AirControl = 0.1f;
	GravityScale = 2.f;
	BrakingDecelerationFalling = 1500.f;
	GroundFriction = 10.f;

	bOrientRotationToMovement = true;
	RotationRate = FRotator(0.f, 540.f, 0.f);
}

float UIgnisCharMovComp::GetMaxSpeed() const
{
	if (bMovementLocked)
	{
		return 0.f;
	}
	if (MovementMode == MOVE_Walking)
	{
		const float BaseSpeed = bWantsToRun ? RunSpeed : WalkSpeed;
		return BaseSpeed;
	}
	return Super::GetMaxSpeed();
}

bool UIgnisCharMovComp::CanAttemptJump() const
{
	return !bMovementLocked && Super::CanAttemptJump();
}



