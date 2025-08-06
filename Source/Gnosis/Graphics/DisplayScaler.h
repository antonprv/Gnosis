// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DisplayScaler.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, NotBlueprintable)
class UDisplayScaler : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class GNOSIS_API IDisplayScaler
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable)
	virtual void SetScreenScaling(UPARAM(ref) const int32& ScreenPercentage, UPARAM(ref) const bool& bIsTSRActive) = 0;
};
