// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

#include "View/Pawns/BasePawn.h"
#include "Model/PawnParameters/Playable/TankDefaultParams.h"
#include "Controller/Interfaces/PlayablePawn.h"
#include "Model/DamageSystem/Interfaces/DamageTaker.h"

#include "TankPawn.generated.h"

/**
 * 
 */
UCLASS()
class GNOSIS_API ATankPawn : public ABasePawn, public IPlayablePawn, public IDamageTaker
{
	GENERATED_BODY()

public:
	ATankPawn();

protected:
	virtual void BeginPlay() override;

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float TurnSpeed { FTankDefaultParams::DEFAULT_TurnSpeed };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MoveForce { FTankDefaultParams::DEFAULT_MoveForce };

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class USpringArmComponent* SpringArm {nullptr};
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class UCameraComponent* TankCamera {nullptr};

private:
	virtual void MovePawn(const float& InputValue) override;
	virtual void RotatePawn(const float& InputValue) override;
	virtual void OnMouseRotation(const FVector& InputValue) override;
	virtual void Fire(const bool& bIsFiring) override;

	UFUNCTION(BlueprintCallable)
	virtual void TakeDamage() override;

	float LinearDamp{ FTankDefaultParams::DEFAULT_LinearDamp };
	float AngularDamp{ FTankDefaultParams::DEFAULT_AngularDanp };
};
