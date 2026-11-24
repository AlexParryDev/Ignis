// Fill out your copyright notice in the Description page of Project Settings.


#include "IgnisPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"


AIgnisPlayerCharacter::AIgnisPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	SpringArmComp->SetupAttachment(RootComponent);
    SpringArmComp->bUsePawnControlRotation = true; 
    SpringArmComp->TargetArmLength = 400.f;
	
	CameraComp = CreateDefaultSubobject<UCameraComponent>("CameraComp");
	CameraComp->SetupAttachment(SpringArmComp);
	CameraComp -> bUsePawnControlRotation = false;
}

// Called when the game starts or when spawned
void AIgnisPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AIgnisPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AIgnisPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

