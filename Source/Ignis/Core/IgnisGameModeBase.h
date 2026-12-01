// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "IgnisGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class IGNIS_API AIgnisGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
public:
	AIgnisGameModeBase();

protected:
	// Set these in the Blueprint
	UPROPERTY(EditDefaultsOnly, Category = "Character")
	TSubclassOf<APawn> TallCharacter;

	UPROPERTY(EditDefaultsOnly, Category = "Character")
	TSubclassOf<APawn> SmallCharacter;
};
	

