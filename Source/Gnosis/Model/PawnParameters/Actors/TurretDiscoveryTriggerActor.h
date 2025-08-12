// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "TurretDiscoveryTriggerActor.generated.h"

/**
 * 
 */
UENUM()
enum class EPlayerTransition : uint8
{
	InsideTrigger,
	OutsideTrigger
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerEnter);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerExit);

UCLASS()
class GNOSIS_API ATurretDiscoveryTriggerActor : public ATriggerBox
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(EEndPlayReason::Type EndPlayReason) override;

public:
	FOnPlayerEnter OnPlayerEnter;
	FOnPlayerExit OnPlayerExit;

private:
	UFUNCTION()
	void OnPlayerEnterTrigger(AActor* OverlappedActor, AActor* OtherActor);
	UFUNCTION()
	void OnPlayerExitTrigger(AActor* OverlappedActor, AActor* OtherActor);
};
