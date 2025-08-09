// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TurretPawn.h"
#include "TankPawn.h"

ATurretPawn::ATurretPawn()
{
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	CollisionCapsule->SetSimulatePhysics(false);
}

void ATurretPawn::BeginPlay()
{
	if (GetWorld() && GetWorld()->GetFirstPlayerController()->GetPawn()->IsA(ATankPawn::StaticClass()))
	{
		TankPawn = Cast<ATankPawn>(GetWorld()->GetFirstPlayerController()->GetPawn());
	}
}

void ATurretPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	TracePlayerPawn();
}

void ATurretPawn::TracePlayerPawn()
{
	FHitResult HitResult {};

	GetWorld()->LineTraceSingleByChannel(
		HitResult,
		GetActorLocation(),
		TankPawn->GetActorLocation(),
		ECC_Visibility);

	if (HitResult.GetActor() == TankPawn)
	{
		RotateHead();
	}
}

void ATurretPawn::RotateHead()
{
	FRotator Rotation = FMath::RInterpTo(
		GetActorRotation(),
		(TankPawn->GetActorLocation() - GetActorLocation()).Rotation(),
		GetWorld()->GetDeltaSeconds(),
		RotationSpeed);

	HeadMesh->SetWorldRotation(Rotation);
}
