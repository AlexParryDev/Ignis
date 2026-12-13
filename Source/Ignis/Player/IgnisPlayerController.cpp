// Fill out your copyright notice in the Description page of Project Settings.

#include "IgnisPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "IgnisPlayerCharacter.h"
#include "Components/IgnisInteractionComp.h"

class UEnhancedInputLocalPlayerSubsystem;

AIgnisPlayerController::AIgnisPlayerController()
{
	InteractionComp = CreateDefaultSubobject<UIgnisInteractionComp>(TEXT("InteractionComp"));
}

void AIgnisPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AIgnisPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComp->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AIgnisPlayerController::HandleMove);
		EnhancedInputComp->BindAction(LookAction, ETriggerEvent::Triggered, this, &AIgnisPlayerController::HandleLook);
		EnhancedInputComp->BindAction(JumpAction, ETriggerEvent::Started, this, &AIgnisPlayerController::HandleJumpStarted);
		EnhancedInputComp->BindAction(JumpAction, ETriggerEvent::Completed, this, &AIgnisPlayerController::HandleJumpCompleted);
		EnhancedInputComp->BindAction(RunAction, ETriggerEvent::Started, this, &AIgnisPlayerController::HandleRunStarted);
		EnhancedInputComp->BindAction(RunAction, ETriggerEvent::Completed, this, &AIgnisPlayerController::HandleRunCompleted);
		EnhancedInputComp->BindAction(InteractAction, ETriggerEvent::Triggered, this, &AIgnisPlayerController::StartInteract);
		EnhancedInputComp->BindAction(ShootAction, ETriggerEvent::Started, this, &AIgnisPlayerController::HandleShootStarted);
	}
}

void AIgnisPlayerController::HandleMove(const FInputActionValue& Value)
{
	if (AIgnisPlayerCharacter* IgnisCharacter = GetIgnisCharacter())
	{
		IgnisCharacter->Move(Value.Get<FVector2D>());
	}
}

void AIgnisPlayerController::HandleLook(const FInputActionValue& Value)
{
	if (AIgnisPlayerCharacter* IgnisCharacter = GetIgnisCharacter())
	{
		IgnisCharacter->Look(Value.Get<FVector2D>());
	}
}

void AIgnisPlayerController::HandleJumpStarted()
{
	if (AIgnisPlayerCharacter* IgnisCharacter = GetIgnisCharacter())
	{
		IgnisCharacter->Jump();
	}
}

void AIgnisPlayerController::HandleJumpCompleted()
{
	if (AIgnisPlayerCharacter* IgnisCharacter = GetIgnisCharacter())
	{
		IgnisCharacter->StopJumping();
	}
}

void AIgnisPlayerController::HandleRunStarted()
{
	if (AIgnisPlayerCharacter* IgnisCharacter = GetIgnisCharacter())
	{
		IgnisCharacter->StartRun();
	}
}

void AIgnisPlayerController::HandleRunCompleted()
{
	if (AIgnisPlayerCharacter* IgnisCharacter = GetIgnisCharacter())
	{
		IgnisCharacter->StopRun();
	}
}

void AIgnisPlayerController::StartInteract()
{
	InteractionComp->Interact();
}

void AIgnisPlayerController::HandleShootStarted()
{
	if (AIgnisPlayerCharacter* IgnisCharacter = GetIgnisCharacter())
	{
		IgnisCharacter->ShootProjectile();
	}
}

AIgnisPlayerCharacter* AIgnisPlayerController::GetIgnisCharacter() const
{
	return Cast<AIgnisPlayerCharacter>(GetPawn());
}
