// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
struct FProjectileDefaultParams
{
	// SpawnProjectileComponent
	static constexpr int DEFAULT_PoolSize = 5;

	// ProjectileBaseActor - movement parameters
	static constexpr float DEFAULT_InitialSpeed = 3000.f;
	static constexpr float DEFAULT_MaxSpeed = 3000.f;
	static constexpr float DEFAULT_MaxRange = 4000.f;
	static constexpr float DEFAULT_ProjectileGravityScale = 0.f;
	static constexpr bool DEFAULT_bRotationFollowsVelocity = true;
	static constexpr bool DEFAULT_bAutoActivate = false;

	// ProjectileBaseActor - lifetime parameters
	static constexpr float DEFAULT_Lifetime = DEFAULT_MaxRange / DEFAULT_InitialSpeed;
};