// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpawnProjectileComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GNOSIS_API USpawnProjectileComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USpawnProjectileComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pool parameters", 
		meta = (Tooltip="How many projectiles does actor have in its' pool"))
	int PoolSize;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pool parameters",
		meta = (Tooltip = "Which projectile to spawn, must inheret from AProjectileBaseActor"))
	TSubclassOf<class AProjectileBaseActor> ProjectileTemplate;

	UFUNCTION(BlueprintCallable, Category = "Pool management")
	AProjectileBaseActor* GetFromProjectilePool();
	UFUNCTION(BlueprintCallable, Category = "Pool management")
	void ResetProjectilePool();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// Pool management
	void InitializeProjectilePool();
	void ClearProjectilePool();

	UPROPERTY()
	TArray<class AProjectileBaseActor*> ProjectilePool;
};
