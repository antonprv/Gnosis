// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

/**
 * This is a collection of default tank parameters for quick and easy edit in-code.
 * This will affect all tanks across all levels.
 */
class GNOSIS_API FTankDefaultParams
{
public:
	FTankDefaultParams();
	~FTankDefaultParams();

	static const float DEFAULT_TurnSpeed;
	static const float DEFAULT_MoveForce;
	static const float DEFAULT_LinearDamp;
	static const float DEFAULT_AngularDanp;
};
