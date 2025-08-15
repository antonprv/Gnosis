// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "ProjectileBaseActor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AProjectileBaseActor::AProjectileBaseActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Capsule Collision"));
	RootComponent = CollisionBox;

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Projectile Mesh"));
	ProjectileMesh->SetupAttachment(CollisionBox);
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ProjectileMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	ProjectileMesh->SetSimulatePhysics(false);
}

// Called when the game starts or when spawned
void AProjectileBaseActor::BeginPlay()
{
	Super::BeginPlay();

	OnActorBeginOverlap.AddDynamic(this, &AProjectileBaseActor::HandleOnBeginOverlap);
	DeactivateProjectile();
}

void AProjectileBaseActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	OnActorBeginOverlap.RemoveDynamic(this, &AProjectileBaseActor::HandleOnBeginOverlap);

	Super::EndPlay(EndPlayReason);
}

void AProjectileBaseActor::HandleOnBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	DeactivateProjectile();
}

void AProjectileBaseActor::ActivateProjectile(const FVector& ActivationLocation, const FRotator& ActivationRotation)
{
	SetActorLocation(ActivationLocation);
	SetActorRotation(ActivationRotation);

	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	CollisionBox->SetSimulatePhysics(true);
	
	ProjectileMesh->SetVisibility(true);

	bIsProjectileActive = true;
}

void AProjectileBaseActor::DeactivateProjectile()
{
	CollisionBox->SetSimulatePhysics(false);
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CollisionBox->SetCollisionResponseToAllChannels(ECR_Ignore);

	ProjectileMesh->SetVisibility(false);

	SetActorLocation(FVector::ZeroVector);
	SetActorRotation(FRotator::ZeroRotator);

	bIsProjectileActive = false;
}

bool AProjectileBaseActor::GetIsProjectileActive()
{
	return bIsProjectileActive;
}
