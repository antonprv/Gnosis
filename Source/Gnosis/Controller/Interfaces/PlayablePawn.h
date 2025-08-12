// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PlayablePawn.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UPlayablePawn : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class GNOSIS_API IPlayablePawn
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void MovePawn(const float& InputValue) = 0;
	virtual void RotatePawn(const float& InputValue) = 0;
	virtual void OnMouseRotation(const FVector& InputValue) = 0; 
	virtual void Fire(const bool& bIsFiring) = 0;
};
