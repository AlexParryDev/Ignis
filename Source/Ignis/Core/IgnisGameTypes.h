#pragma once

#define COLLISION_INTERACT ECC_GameTraceChannel1
#define COLLISION_PROJECTILE ECC_GameTraceChannel2

UENUM(BlueprintType)
enum class EIgnisElement : uint8
{
	None,
	Electric,
	Fire,
	Water
};