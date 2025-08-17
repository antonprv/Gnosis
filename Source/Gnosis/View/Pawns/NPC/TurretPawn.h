// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "View/Pawns/BasePawn.h"
#include "Model/PawnParameters/Actors/TurretDiscoveryTriggerActor.h"
#include "Model/DamageSystem/Interfaces/DamageTaker.h"
#include "TimerManager.h"
#include "TurretPawn.generated.h"

/**
 * 
 */
UCLASS()
class GNOSIS_API ATurretPawn : public ABasePawn, public IDamageTaker
{
	GENERATED_BODY()

public:
	ATurretPawn();
	
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret rotation")
	float RotationSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Fire",
		meta = (Tooltip = "If there is this many degrees difference between turret rotation and player rotation, start firing"))
	float FireTolerance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Fire",
		meta = (Tooltip = "How many seconds go betweeb firig shots"))
	float FireRateSeconds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Fire",
		meta = (Tooltip = "How many sesonds pass before the first shot"))
	float FireDelaySeconds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool bIsDebugTraceEnabled {false};

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY()
	class ATankPawn* TankPawn {nullptr};
	UPROPERTY()
	EPlayerTransition PlayerTransition { EPlayerTransition::OutsideTrigger };

	UPROPERTY()
	TArray<AActor*> FoundTriggerActors {};

	UFUNCTION()
	void HandleOnPlayerEnter();
	UFUNCTION()
	void HandleOnPlayerExit();

	void RotateHead();
	void TracePlayerPawn();
	void DebugTrace();

	UFUNCTION(BlueprintCallable)
	virtual void TakeDamage() override;

	bool bCanFireAtPlayer;
	FTimerHandle FireAtPlayerHandle;
	void FireAtPlayer();
};
