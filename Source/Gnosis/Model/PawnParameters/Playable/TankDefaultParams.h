// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

/**
 * This is a collection of default tank parameters for quick and easy edit in-code.
 * This will affect all tanks across all levels.
 */
struct FTankDefaultParams
{
	static constexpr float DEFAULT_TurnSpeed = 2.0f;
	static constexpr float DEFAULT_MoveForce = 3000.0f;
	static constexpr float DEFAULT_LinearDamp = 4.0f;
	static constexpr float DEFAULT_AngularDanp = 10.0f;
};
