// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "BasePawn.h"
#include "View/Actors/Projectiles/ProjectileBaseActor.h"
#include "View/Pawns/Components/SpawnProjectileComponent.h"
#include "Components/DecalComponent.h"

// Sets default values
ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	CollisionCapsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision Capsule"));
	RootComponent = CollisionCapsule;
	CollisionCapsule->SetCapsuleRadius(CollisionCapsuleRadius);
	CollisionCapsule->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionCapsule->SetCollisionResponseToAllChannels(ECR_Block);
	CollisionCapsule->SetSimulatePhysics(true);
	CollisionCapsule->BodyInstance.bLockXRotation = true;
	CollisionCapsule->BodyInstance.bLockYRotation = true;
	CollisionCapsule->BodyInstance.AngularDamping = 1.1f;
	CollisionCapsule->BodyInstance.LinearDamping = 2.f;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh"));
	BaseMesh->SetupAttachment(CollisionCapsule);
	BaseMesh->SetReceivesDecals(false);
	BaseMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	DecalShadow = CreateDefaultSubobject<UDecalComponent>(TEXT("Decal Shadow"));
	DecalShadow->SetupAttachment(BaseMesh);
	DecalShadow->SetRelativeLocation(FVector(0.f, 0.f, -CollisionCapsule->GetScaledCapsuleHalfHeight())); //bottom of the capsule
	DecalShadow->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f)); //face down

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head Mesh"));
	HeadMesh->SetupAttachment(BaseMesh);
	HeadMesh->SetReceivesDecals(false);
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Projectile Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(HeadMesh);

	ProjectilePoolSpawner = CreateDefaultSubobject<USpawnProjectileComponent>(TEXT("Projectile Pool Spawner"));
}

void ABasePawn::RotateHeadMesh(const FVector& TargetLocationWorldSpace)
{
	FVector LookAtRotation = TargetLocationWorldSpace - GetActorLocation();

	HeadMesh->SetWorldRotation(FRotator(0.f, LookAtRotation.Rotation().Yaw, 0.f));
}


void ABasePawn::SpawnProjectile()
{	
	AProjectileBaseActor* Projectile = ProjectilePoolSpawner->GetFromProjectilePool();

	if (Projectile)
	{
		Projectile->ActivateProjectile(
			ProjectileSpawnPoint->GetComponentLocation(),
			ProjectileSpawnPoint->GetComponentRotation());
	}

#if !UE_BUILD_SHIPPING
	if (bIsProjectileDebugEnabled)
	{
		DebugSpawnProjectile();
	}
#endif
}

void ABasePawn::DebugSpawnProjectile()
{
	if (GetWorld())
	{
		DrawDebugSphere(
			GetWorld(),
			ProjectileSpawnPoint->GetComponentLocation(),
			16.f,
			16,
			FColor::Blue,
			false,
			1.f);
	}
}
