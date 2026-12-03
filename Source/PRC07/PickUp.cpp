#include "PickUp.h"

#include "Components/SphereComponent.h"

#include "Components/StaticMeshComponent.h"

#include "GameFramework/RotatingMovementComponent.h"

#include "Kismet/GameplayStatics.h"

#include "HeroCharacter.h"

APickup::APickup()

{

	PrimaryActorTick.bCanEverTick = false;

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));

	Sphere->SetSphereRadius(60.f);

	Sphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	SetRootComponent(Sphere);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));

	Mesh->SetupAttachment(Sphere);

	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Spins the pickup so the player notices it. No Tick needed.

	Spin =
		CreateDefaultSubobject<URotatingMovementComponent>(TEXT("Spin"));

	Spin->RotationRate = FRotator(0.f, 90.f, 0.f);

}

void APickup::BeginPlay()

{

	Super::BeginPlay();

	// Call OnOverlap whenever something walks into the sphere.

	Sphere->OnComponentBeginOverlap.AddDynamic(this,
		&APickup::OnOverlap);

}

void APickup::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,

	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,

	bool bFromSweep, const FHitResult& SweepResult)

{

	AHeroCharacter* Hero = Cast<AHeroCharacter>(OtherActor);

	if (!Hero) return; // only the hero collects

	if (ScoreValue != 0) Hero->AddScore(ScoreValue);

	if (HealValue > 0.f) Hero->Heal(HealValue);

	if (PickupSound)

	{

		UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());

	}

	Destroy();

}