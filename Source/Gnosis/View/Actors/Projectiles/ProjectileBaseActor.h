// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectileBaseActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHitSomething);

UCLASS()
class GNOSIS_API AProjectileBaseActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectileBaseActor();

	void ActivateProjectile(const FVector& ActivationLocation, const FRotator& ActivationRotation);
	void DeactivateProjectile();

	bool GetIsProjectileActive();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UStaticMeshComponent* ProjectileMesh {nullptr};
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class UBoxComponent* CollisionBox {nullptr};

private:
	bool bIsProjectileActive;

	UFUNCTION()
	void HandleOnBeginOverlap(AActor* OverlappedActor, AActor* OtherActor);
};
