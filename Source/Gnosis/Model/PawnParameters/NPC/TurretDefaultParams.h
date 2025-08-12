// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class GNOSIS_API FTurretDefaultParams
{
public:
	FTurretDefaultParams();
	~FTurretDefaultParams();

	static float DEFAULT_RotationSpeed;
	static float DEFAULT_FireTolerance;
	static float DEFAULT_FireRateSeconds;
	static float DEFAULT_FireDelaySeconds;
};
