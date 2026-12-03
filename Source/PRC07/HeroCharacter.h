#pragma once

#include "CoreMinimal.h"

#include "GameFramework/Character.h"

#include "HeroCharacter.generated.h"

class USpringArmComponent;

class UCameraComponent;

class UInputMappingContext;

class UInputAction;

struct FInputActionValue;

UCLASS()

class PRC07_API AHeroCharacter : public ACharacter

{

	GENERATED_BODY()

public:

	AHeroCharacter();

protected:

	virtual void BeginPlay() override;

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// Camera: a spring arm holds the camera behind the hero.

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")

	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")

	TObjectPtr<UCameraComponent> Camera;

	// Input: empty slots here, filled in BP_Hero's Details panel.

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")

	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")

	TObjectPtr<UInputAction> IA_Move;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")

	TObjectPtr<UInputAction> IA_Look;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")

	TObjectPtr<UInputAction> IA_Jump;

private:

	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);

};