// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "ProjectileBaseActor.generated.h"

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
	virtual void EndPlay(EEndPlayReason::Type EndPlayReason) override;

	// Base Elements
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UStaticMeshComponent* ProjectileMesh {nullptr};
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class UBoxComponent* CollisionBox {nullptr};

	// UProjectileMovementComponent parameters
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Projectile Movement")
	class UProjectileMovementComponent* MovementComponent {nullptr};
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile Movement")
	float InitialSpeed;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile Movement")
	float MaxSpeed;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile Movement")
	float MaxRange;

	// Projectile lifetime
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile Lifetime")
	float Lifetime;

private:
	bool bIsProjectileActive; // tracker boolean

	// Projectile lifetime internals
	FTimerHandle LifetimeHandle;
	float TravelledDistance { 0.f };

	// Deactivate projectile when it is hitting something
	void NotifyHit(
		class UPrimitiveComponent* MyComp,
		AActor* Other,
		class UPrimitiveComponent* OtherComp,
		bool bSelfMoved,
		FVector HitLocation,
		FVector HitNormal,
		FVector NormalImpulse,
		const FHitResult& Hit);

	TMap<AActor*, class IDamageTaker*> TargetsCache; 
};
