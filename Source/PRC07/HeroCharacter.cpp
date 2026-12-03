#include "HeroCharacter.h"

#include "GameFramework/SpringArmComponent.h"

#include "Camera/CameraComponent.h"

#include "GameFramework/CharacterMovementComponent.h"

#include "EnhancedInputComponent.h"

#include "EnhancedInputSubsystems.h"

#include "InputActionValue.h"

AHeroCharacter::AHeroCharacter()

{

	PrimaryActorTick.bCanEverTick = false;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));

	SpringArm->SetupAttachment(RootComponent);

	SpringArm->TargetArmLength = 400.f;

	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));

	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

	Camera->bUsePawnControlRotation = false;

	// The hero turns to face where it moves; the mouse turns only the camera.

	bUseControllerRotationYaw = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;

	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);

}

void AHeroCharacter::BeginPlay()

{

	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))

	{

		if (UEnhancedInputLocalPlayerSubsystem* Sub =

			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(

				PC->GetLocalPlayer()))

		{

			Sub->AddMappingContext(DefaultMappingContext, 0);

		}

	}

}

void AHeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)

{

	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC =

		Cast<UEnhancedInputComponent>(PlayerInputComponent))

	{

		EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AHeroCharacter::Move);

		EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AHeroCharacter::Look);

		EIC->BindAction(IA_Jump, ETriggerEvent::Started, this, &ACharacter::Jump);

		EIC->BindAction(IA_Jump, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

	}

}

void AHeroCharacter::Move(const FInputActionValue& Value)

{

	const FVector2D Input = Value.Get<FVector2D>();

	if (!Controller) return;

	// Move relative to where the camera looks, ignoring its up/down tilt.

	const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, Input.Y); // W / S

	AddMovementInput(Right, Input.X); // A / D

}

void AHeroCharacter::Look(const FInputActionValue& Value)

{

	const FVector2D Input = Value.Get<FVector2D>();

	if (!Controller) return;

	AddControllerYawInput(Input.X);

	AddControllerPitchInput(Input.Y);

}