// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "SpawnProjectileComponent.h"
#include "View/Actors/Projectiles/ProjectileBaseActor.h"
#include "Model/PawnParameters/Actors/TurretDiscoveryTriggerActor.h"
#include "Model/ProjectileParameters/ProjectileDefaultPrams.h"

// Sets default values for this component's properties
USpawnProjectileComponent::USpawnProjectileComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	PoolSize = FProjectileDefaultPrams::DEFAULT_PoolSize;
}

// Called when the game starts
void USpawnProjectileComponent::BeginPlay()
{
	Super::BeginPlay();

	InitializeProjectilePool();
}

void USpawnProjectileComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClearProjectilePool();

	Super::EndPlay(EndPlayReason);
}

void USpawnProjectileComponent::InitializeProjectilePool()
{
	for (int I = 0; I < PoolSize; ++I)
	{
		AProjectileBaseActor* PooledProjectile = GetWorld()->SpawnActor<AProjectileBaseActor>(
			ProjectileTemplate, FVector::ZeroVector, FRotator::ZeroRotator);

		if (PooledProjectile)
		{
			ProjectilePool.Add(PooledProjectile);
		}
	}
}

// This just returns projectile from the pool, you still need to activate it manually in Actor code
AProjectileBaseActor* USpawnProjectileComponent::GetFromProjectilePool()
{
	for (AProjectileBaseActor* Projectile : ProjectilePool)
	{
		if (Projectile && !Projectile->GetIsProjectileActive())
		{
			return Projectile;
		}
	}
	
	ResetProjectilePool();

	for (AProjectileBaseActor* Projectile : ProjectilePool)
	{
		if (Projectile && !Projectile->GetIsProjectileActive())
		{
			return Projectile;
		}
	}

	return nullptr; //if this returns, there is clearly a mistake
}

void USpawnProjectileComponent::ResetProjectilePool()
{
	for (AProjectileBaseActor* Projectile : ProjectilePool)
	{
		if (Projectile)
		{
			Projectile->DeactivateProjectile();
		}
	}
}

// NEVER call this outside of EndPlay or similar function
void USpawnProjectileComponent::ClearProjectilePool()
{
	for (AProjectileBaseActor*& Projectile : ProjectilePool)
	{
		if (Projectile)
		{
			Projectile->Destroy();
			Projectile = nullptr;
		}
	}
	ProjectilePool.Empty();
}
