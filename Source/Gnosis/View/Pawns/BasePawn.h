// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/CapsuleComponent.h"
#include "BasePawn.generated.h"

UCLASS()
class GNOSIS_API ABasePawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ABasePawn();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsProjectileDebugEnabled {false};

	void RotateHeadMesh(const FVector& TargetLocationWorldSpace);
	void SpawnProjectile();
	void DebugSpawnProjectile();

public:	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CollisionCapsuleRadius {30};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UCapsuleComponent* CollisionCapsule {nullptr};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* BaseMesh {nullptr};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* HeadMesh {nullptr};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	USceneComponent* ProjectileSpawnPoint {nullptr};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fake shadows")
	class UDecalComponent* DecalShadow {nullptr};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fake shadows")
	float DecalProjectionDistance {100.f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fake shadows")
	float DecalTraceDistance {1000.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head rotation interp speed")
	float InterpSpeed {2.f};
};
