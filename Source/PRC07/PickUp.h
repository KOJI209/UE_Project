#pragma once

#include "CoreMinimal.h"

#include "GameFramework/Actor.h"

#include "PickUp.generated.h"

class USphereComponent;

class UStaticMeshComponent;

class URotatingMovementComponent;

class USoundBase;

UCLASS()

class PRC07_API APickup : public AActor

{

	GENERATED_BODY()

public:

	APickup();

protected:

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")

	TObjectPtr<USphereComponent> Sphere;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")

	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")

	TObjectPtr<URotatingMovementComponent> Spin;

	// What this pickup gives. Each Blueprint child sets its own values.

	UPROPERTY(EditAnywhere, Category = "Pickup")

	int32 ScoreValue = 10;

	UPROPERTY(EditAnywhere, Category = "Pickup")

	float HealValue = 0.f;

	UPROPERTY(EditAnywhere, Category = "Pickup")

	TObjectPtr<USoundBase> PickupSound;

private:

	UFUNCTION()

	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,

		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,

		bool bFromSweep, const FHitResult& SweepResult);

};
