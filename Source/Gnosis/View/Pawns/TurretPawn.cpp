// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TurretPawn.h"
#include "TankPawn.h"

#if !UE_BUILD_SHIPPING
#include "DrawDebugHelpers.h"
#endif

ATurretPawn::ATurretPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	CollisionCapsule->SetSimulatePhysics(false);
}

void ATurretPawn::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld() && GetWorld()->GetFirstPlayerController()->GetPawn()->IsA(ATankPawn::StaticClass()))
	{
		TankPawn = Cast<ATankPawn>(GetWorld()->GetFirstPlayerController()->GetPawn());

		if (TankPawn)
		{
			UE_LOG(LogTemp, Display, TEXT("TURRET: FOUND TANK PAWN"));
		}
	}
}

void ATurretPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!TankPawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("TURRET: TANK PAWN IS NULL"));
		return;
	}

	TracePlayerPawn();
}

void ATurretPawn::TracePlayerPawn()
{
	FHitResult HitResult {};

	FCollisionQueryParams  Params;
	Params.AddIgnoredActor(this);

	GetWorld()->LineTraceSingleByChannel(
		HitResult,
		GetActorLocation(),
		TankPawn->GetActorLocation(),
		ECC_Visibility,
		Params);

#if !UE_BUILD_SHIPPING
	if (bIsDebugTraceEnabled)
	{
		DebugTrace();
	}
#endif

	if (HitResult.GetActor() == TankPawn)
	{
		RotateHead();
	}
}


void ATurretPawn::RotateHead()
{
	FRotator Rotation = FMath::RInterpTo(
		HeadMesh->GetComponentRotation(),
		(TankPawn->GetActorLocation() - GetActorLocation()).Rotation(),
		GetWorld()->GetDeltaSeconds(),
		RotationSpeed);

	HeadMesh->SetWorldRotation(Rotation);
}

void ATurretPawn::DebugTrace()
{
	DrawDebugLine(
		GetWorld(),
		HeadMesh->GetComponentLocation(),
		TankPawn->GetActorLocation(),
		FColor::Emerald);
}
