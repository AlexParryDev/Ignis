// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisGameModeBase.h"

#include "Player/IgnisPlayerController.h"

AIgnisGameModeBase::AIgnisGameModeBase()
{
	PlayerControllerClass = AIgnisPlayerController::StaticClass();
}
