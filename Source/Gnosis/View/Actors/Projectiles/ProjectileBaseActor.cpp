// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "ProjectileBaseActor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Model/ProjectileParameters/ProjectileDefaultParams.h"
#include "Model/DamageSystem/Interfaces/DamageTaker.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AProjectileBaseActor::AProjectileBaseActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Add default values to variables
	InitialSpeed = FProjectileDefaultParams::DEFAULT_InitialSpeed;
	MaxSpeed = FProjectileDefaultParams::DEFAULT_MaxSpeed;
	MaxRange = FProjectileDefaultParams::DEFAULT_MaxRange; // Max travel distance
	Lifetime = FProjectileDefaultParams::DEFAULT_Lifetime; // MaxRange / MaxSpeed
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Capsule Collision"));
	CollisionBox->SetSimulatePhysics(false);
	RootComponent = CollisionBox;

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Projectile Mesh"));
	ProjectileMesh->SetupAttachment(CollisionBox);
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ProjectileMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	ProjectileMesh->SetSimulatePhysics(false);
	ProjectileMesh->SetGenerateOverlapEvents(false);

	MovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement Component"));
	MovementComponent->SetUpdatedComponent(CollisionBox);
	MovementComponent->InitialSpeed = InitialSpeed;
	MovementComponent->MaxSpeed = MaxSpeed;
	MovementComponent->bAutoActivate = FProjectileDefaultParams::DEFAULT_bAutoActivate;
	MovementComponent->bRotationFollowsVelocity = FProjectileDefaultParams::DEFAULT_bRotationFollowsVelocity;

}

// Called when the game starts or when spawned
void AProjectileBaseActor::BeginPlay()
{
	Super::BeginPlay();

	CollisionBox->OnComponentHit.AddDynamic(this, &AProjectileBaseActor::HandleBoxHit);
	DeactivateProjectile();
}

void AProjectileBaseActor::EndPlay(EEndPlayReason::Type EndPlayReason)
{
	CollisionBox->OnComponentHit.RemoveDynamic(this, &AProjectileBaseActor::HandleBoxHit);
	
	TargetsCache.Empty();

	Super::EndPlay(EndPlayReason);
}

void AProjectileBaseActor::HandleBoxHit(
	UPrimitiveComponent* HitComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	if (bIsProjectileActive)
	{
		DeactivateProjectile();
	}

	if (!Hit.GetActor())
	{
		return;
	}

	UE_LOG(LogTemp, Display, TEXT("Projectile stopped! Hit Actor: %s"),
		*GetNameSafe(Hit.GetActor()));

	bool bIsCached = TargetsCache.Contains(Hit.GetActor());

	if (Hit.GetActor() && !bIsCached && Hit.GetActor()->GetClass()->ImplementsInterface(UDamageTaker::StaticClass()))
	{
		IDamageTaker* DamageTaker = Cast<IDamageTaker>(Hit.GetActor());
		DamageTaker->TakeDamage();
		TargetsCache.Add(Hit.GetActor(), DamageTaker);
	}
	else if (Hit.GetActor() && bIsCached)
	{
		TargetsCache[Hit.GetActor()]->TakeDamage();
	}
}


void AProjectileBaseActor::ActivateProjectile(const FVector& ActivationLocation, const FRotator& ActivationRotation)
{
	SetActorLocation(ActivationLocation);
	SetActorRotation(ActivationRotation);

	ProjectileMesh->SetVisibility(true);
	SetActorTickEnabled(true);

	CollisionBox->SetCollisionProfileName(TEXT("Projectile"));
	SetActorEnableCollision(true);
	CollisionBox->SetGenerateOverlapEvents(true);

	// Ensure movement updates the right component
	if (MovementComponent->UpdatedComponent != CollisionBox)
	{
		MovementComponent->SetUpdatedComponent(CollisionBox);
	}

	MovementComponent->StopMovementImmediately();
	MovementComponent->Velocity = GetActorForwardVector() * MovementComponent->InitialSpeed;
	MovementComponent->Activate(true);

	bIsProjectileActive = true;

	// Projectile lifetime
	if (!GetWorldTimerManager().IsTimerActive(LifetimeHandle))
	{
		GetWorldTimerManager().SetTimer(LifetimeHandle, this, &AProjectileBaseActor::DeactivateProjectile, Lifetime, false);
	}
}

void AProjectileBaseActor::DeactivateProjectile()
{
	if (!bIsProjectileActive)
	{
		return;
	}

	bIsProjectileActive = false;

	ProjectileMesh->SetVisibility(false);

	MovementComponent->StopMovementImmediately();
	MovementComponent->Deactivate();

	SetActorTickEnabled(false);
	SetActorEnableCollision(false);
	CollisionBox->SetGenerateOverlapEvents(false);

	// Clear when projectile should disappear
	if (GetWorldTimerManager().IsTimerActive(LifetimeHandle))
	{
		GetWorldTimerManager().ClearTimer(LifetimeHandle);
	}
}

bool AProjectileBaseActor::GetIsProjectileActive()
{
	return bIsProjectileActive;
}
