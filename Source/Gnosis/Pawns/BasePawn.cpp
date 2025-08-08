// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "BasePawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/DecalComponent.h"

// Sets default values
ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionCapsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision Capsule"));
	RootComponent = CollisionCapsule;
	CollisionCapsule->SetCapsuleRadius(CollisionCapsuleRadius);
	CollisionCapsule->SetCollisionResponseToAllChannels(ECR_Block);
	CollisionCapsule->SetSimulatePhysics(true);
	CollisionCapsule->BodyInstance.bLockXRotation = true;
	CollisionCapsule->BodyInstance.bLockYRotation = true;
	CollisionCapsule->BodyInstance.AngularDamping = 10.f;
	CollisionCapsule->BodyInstance.LinearDamping = 10.f;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh"));
	BaseMesh->SetupAttachment(CollisionCapsule);
	BaseMesh->SetReceivesDecals(false);

	DecalShadow = CreateDefaultSubobject<UDecalComponent>(TEXT("Decal Shadow"));
	DecalShadow->SetupAttachment(BaseMesh);
	DecalShadow->SetRelativeLocation(FVector(0.f, 0.f, -CollisionCapsule->GetScaledCapsuleHalfHeight())); //bottom of the capsule
	DecalShadow->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f)); //face down

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head Mesh"));
	HeadMesh->SetupAttachment(BaseMesh);
	HeadMesh->SetReceivesDecals(false);

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Projectile Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(HeadMesh);
}

// Called when the game starts or when spawned
void ABasePawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateDecalPosition();
}

// Called to bind functionality to input
void ABasePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ABasePawn::UpdateDecalPosition()
{
	FVector TraceStart = GetActorLocation();
	FVector TraceEnd = TraceStart - FVector(0, 0, 1000.f);
	FHitResult HitResult;

	if (GetWorld())
	{
		if (GetWorld()->LineTraceSingleByChannel(
			HitResult,
			TraceStart,
			TraceEnd,
			ECC_Visibility
		))
		{
			FVector NewLocation = HitResult.Location + FVector(0.f, 0.f, DecalZOffset);
			DecalShadow->SetWorldLocation(NewLocation);
		}
	}
}

