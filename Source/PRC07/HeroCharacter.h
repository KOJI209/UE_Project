#pragma once

#include "CoreMinimal.h"

#include "GameFramework/Character.h"

#include "HeroCharacter.generated.h"

class USpringArmComponent;

class UCameraComponent;

class UInputMappingContext;

class UInputAction;

class UHeroHUDWidget;

struct FInputActionValue;


// Delegates: "something changed" messages that other objects can listen to.

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, NewHealth, float, NewMaxHealth);

UCLASS()

class PRC07_API AHeroCharacter : public ACharacter

{

	GENERATED_BODY()

public:

	AHeroCharacter();
	// Stats: pickups and damage change them only through these functions.

	UFUNCTION(BlueprintCallable, Category = "Stats")

	void AddScore(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Stats")

	void Heal(float Amount);

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,

		AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION(BlueprintPure, Category = "Stats")

	int32 GetScore() const { return Score; }

	UFUNCTION(BlueprintPure, Category = "Stats")

	float GetHealth() const { return Health; }

	UFUNCTION(BlueprintPure, Category = "Stats")

	float GetMaxHealth() const { return MaxHealth; }

	// Anyone can listen. The HUD does, so it only updates when a value changes.

	UPROPERTY(BlueprintAssignable, Category = "Stats")

	FOnScoreChanged OnScoreChanged;

	UPROPERTY(BlueprintAssignable, Category = "Stats")

	FOnHealthChanged OnHealthChanged;

	// Stats. Score and Health can be watched in Play, but only C++ changes them.

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")

	float MaxHealth = 100.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Stats")

	float Health = 0.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Stats")

	int32 Score = 0;

	// HUD: the widget class is picked in BP_Hero (WBP_HUD).

	UPROPERTY(EditAnywhere, Category = "HUD")

	TSubclassOf<UHeroHUDWidget> HUDClass;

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

//void AHeroCharacter::BeginPlay()
//
//{
//
//	Super::BeginPlay();
//
//	Health = MaxHealth; // before the HUD is made, so it shows a full bar
//
//	if (APlayerController* PC = Cast<APlayerController>(GetController()))
//
//	{
//
//		if (UEnhancedInputLocalPlayerSubsystem* Sub =
//
//			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
//
//				PC->GetLocalPlayer()))
//
//		{
//
//			Sub->AddMappingContext(DefaultMappingContext, 0);
//
//		}
//		if (HUDClass)
//
//		{
//
//			if (UHeroHUDWidget* HUD = CreateWidget<UHeroHUDWidget>(PC, HUDClass))
//
//			{
//
//				HUD->AddToViewport();
//
//			}
//
//		}
//
//	}

}