// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class GNOSIS_API FGraphicsSettings
{
public:
	FGraphicsSettings();
	~FGraphicsSettings();

	static void SetLowScalability();
	static void SetMaxFPS(const int32& MaxFPS);
	static void SetScreenScaling(const int32& ScreenPercentage, const bool& bIsTSRActive);
};
