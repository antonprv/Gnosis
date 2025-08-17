// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TurretPawn.h"
#include "View/Pawns/Playable/TankPawn.h"
#include "Model/PawnParameters/NPC/TurretDefaultParams.h"
#include "Kismet/GameplayStatics.h"

#include "Model/Utilities/GnosisUtils.h"

#if !UE_BUILD_SHIPPING
#include "DrawDebugHelpers.h"
#endif

ATurretPawn::ATurretPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	CollisionCapsule->SetSimulatePhysics(false);

	RotationSpeed = FTurretDefaultParams::DEFAULT_RotationSpeed;
	FireTolerance = FTurretDefaultParams::DEFAULT_FireTolerance;
	FireRateSeconds = FTurretDefaultParams::DEFAULT_FireRateSeconds;
	FireDelaySeconds = FTurretDefaultParams::DEFAULT_FireDelaySeconds;
}

void ATurretPawn::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld()->GetFirstPlayerController()->GetPawn()->IsA(ATankPawn::StaticClass()))
	{
		TankPawn = DEBUG_CAST_LOG(ATankPawn, GetWorld()->GetFirstPlayerController()->GetPawn());
	}

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATurretDiscoveryTriggerActor::StaticClass(), FoundTriggerActors);
	if (FoundTriggerActors.Num() > 0)
	{
		for (AActor* Actor : FoundTriggerActors)
		{
			if (ATurretDiscoveryTriggerActor* TriggerActor = Cast<ATurretDiscoveryTriggerActor>(Actor))
			{
				TriggerActor->OnPlayerEnter.AddDynamic(this, &ATurretPawn::HandleOnPlayerEnter);
				TriggerActor->OnPlayerExit.AddDynamic(this, &ATurretPawn::HandleOnPlayerExit);
			}
		}
	}
}

void ATurretPawn::HandleOnPlayerEnter()
{
	PlayerTransition = EPlayerTransition::InsideTrigger;
}

void ATurretPawn::HandleOnPlayerExit()
{
	PlayerTransition = EPlayerTransition::OutsideTrigger;
}

void ATurretPawn::EndPlay(EEndPlayReason::Type EndPlayReason)
{
	if (FoundTriggerActors.Num() > 0)
	{
		for (AActor* Actor : FoundTriggerActors)
		{
			if (ATurretDiscoveryTriggerActor* TriggerActor = Cast<ATurretDiscoveryTriggerActor>(Actor))
			{
				TriggerActor->OnPlayerEnter.RemoveDynamic(this, &ATurretPawn::HandleOnPlayerEnter);
				TriggerActor->OnPlayerExit.RemoveDynamic(this, &ATurretPawn::HandleOnPlayerExit);
			}
		}
	}

	Super::EndPlay(EndPlayReason);
}


void ATurretPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!TankPawn)
	{
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			TankPawn = Cast<ATankPawn>(PC->GetPawn());
		}
	}

	if (!TankPawn)
	{
		return;
	}

	if (PlayerTransition == EPlayerTransition::InsideTrigger)
	{
		TracePlayerPawn();
		FireAtPlayer();
	}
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
		bCanFireAtPlayer = true;
		RotateHead();
	}
	else if(HitResult.GetActor() != TankPawn)
	{
		bCanFireAtPlayer = false;
	}
}


void ATurretPawn::RotateHead()
{

	FRotator TargetRotation = (TankPawn->GetActorLocation() - GetActorLocation()).Rotation();

	FRotator Rotation = FMath::RInterpTo(
		HeadMesh->GetComponentRotation(),
		TargetRotation,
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

void ATurretPawn::TakeDamage()
{
	UE_LOG(LogTemp, Display, TEXT("Turret took damage!"))
}

void ATurretPawn::FireAtPlayer()
{
	FRotator TargetRotation = (TankPawn->GetActorLocation() - GetActorLocation()).Rotation();

	const float YawDiff = FMath::Abs(FRotator::NormalizeAxis(
		HeadMesh->GetComponentRotation().Yaw - TargetRotation.Yaw));

	const bool bIsFacingPlayer = YawDiff <= FireTolerance;

	if (bIsFacingPlayer && bCanFireAtPlayer)
	{
		if (!GetWorldTimerManager().IsTimerActive(FireAtPlayerHandle) || !FireAtPlayerHandle.IsValid())
		{
			GetWorldTimerManager().SetTimer(
				FireAtPlayerHandle,
				this,
				&ATurretPawn::SpawnProjectile,
				FireRateSeconds,
				true,
				FireDelaySeconds);
		}
	}
	else if (!bIsFacingPlayer || !bCanFireAtPlayer)
	{
		if (GetWorldTimerManager().IsTimerActive(FireAtPlayerHandle))
		{
			GetWorldTimerManager().ClearTimer(FireAtPlayerHandle);
			FireAtPlayerHandle.Invalidate();
		}
	}
}
