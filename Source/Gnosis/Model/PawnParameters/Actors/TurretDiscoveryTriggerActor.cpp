// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TurretDiscoveryTriggerActor.h"
#include "Controller/Interfaces/PlayablePawn.h"

void ATurretDiscoveryTriggerActor::BeginPlay()
{
	OnActorBeginOverlap.AddDynamic(this, &ATurretDiscoveryTriggerActor::OnPlayerEnterTrigger);
	OnActorEndOverlap.AddDynamic(this, &ATurretDiscoveryTriggerActor::OnPlayerExitTrigger);
}

void ATurretDiscoveryTriggerActor::EndPlay(EEndPlayReason::Type EndPlayReason)
{
	OnActorBeginOverlap.RemoveDynamic(this, &ATurretDiscoveryTriggerActor::OnPlayerEnterTrigger);
	OnActorEndOverlap.RemoveDynamic(this, &ATurretDiscoveryTriggerActor::OnPlayerExitTrigger);
}

void ATurretDiscoveryTriggerActor::OnPlayerEnterTrigger(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor && OtherActor->GetClass()->ImplementsInterface(UPlayablePawn::StaticClass()))
	{
		OnPlayerTransition.Broadcast(EPlayerTransition::InsideTrigger);
		UE_LOG(LogTemp, Display, TEXT("Player pawn detected: IN"));
	}
}

void ATurretDiscoveryTriggerActor::OnPlayerExitTrigger(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor && OtherActor->GetClass()->ImplementsInterface(UPlayablePawn::StaticClass()))
	{
		OnPlayerTransition.Broadcast(EPlayerTransition::OutsideTrigger);
		UE_LOG(LogTemp, Display, TEXT("Player pawn detected: OUT"));
	}
}
