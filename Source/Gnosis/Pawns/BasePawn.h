// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BasePawn.generated.h"

UCLASS()
class GNOSIS_API ABasePawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ABasePawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UDecalComponent* DecalShadow {nullptr};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DecalProjectionDistance {100.f};
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DecalZOffset {10.f};
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DecalTraceDistance {1000.f};

	void UpdateDecalPosition();
};
