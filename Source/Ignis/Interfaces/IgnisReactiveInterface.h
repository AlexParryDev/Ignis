// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IgnisReactiveInterface.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UIgnisReactiveInterface : public UInterface
{
	GENERATED_BODY()
};

class IGNIS_API IIgnisReactiveInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Element")
	void React(EIgnisElement Element, AActor* Actor);
};
