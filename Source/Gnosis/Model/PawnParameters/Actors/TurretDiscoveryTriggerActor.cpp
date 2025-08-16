// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TurretDiscoveryTriggerActor.h"
#include "Controller/Interfaces/PlayablePawn.h"

void ATurretDiscoveryTriggerActor::NotifyActorBeginOverlap(AActor* OtherActor)
{
	if (OtherActor && OtherActor->GetClass()->ImplementsInterface(UPlayablePawn::StaticClass()))
	{
		OnPlayerEnter.Broadcast();
		UE_LOG(LogTemp, Display, TEXT("Player pawn detected: IN"));
	}
}

void ATurretDiscoveryTriggerActor::NotifyActorEndOverlap(AActor* OtherActor)
{
	if (OtherActor && OtherActor->GetClass()->ImplementsInterface(UPlayablePawn::StaticClass()))
	{
		OnPlayerExit.Broadcast();
		UE_LOG(LogTemp, Display, TEXT("Player pawn detected: OUT"));
	}
}
