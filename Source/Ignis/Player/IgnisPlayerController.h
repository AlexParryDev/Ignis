// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "IgnisPlayerController.generated.h"

class UIgnisInteractionComp;
struct FInputActionValue;
class AIgnisPlayerCharacter;
class UInputAction;
class UInputMappingContext;
struct FInputActionInstance;
/**
 * 
 */
UCLASS()
class IGNIS_API AIgnisPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AIgnisPlayerController();
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
private:
	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleJumpStarted();
	void HandleJumpCompleted();
	void HandleRunStarted();
	void HandleRunCompleted();
	void StartInteract();
	void HandleShootStarted();

	AIgnisPlayerCharacter* GetIgnisCharacter() const;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> RunAction;
	
	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ShootAction;
	
	UPROPERTY(VisibleAnywhere, Category="Component")
	TObjectPtr<UIgnisInteractionComp> InteractionComp;
	
};


