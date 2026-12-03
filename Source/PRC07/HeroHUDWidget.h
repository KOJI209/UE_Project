#pragma once

#include "CoreMinimal.h"

#include "Blueprint/UserWidget.h"

#include "HeroHUDWidget.generated.h"

class UTextBlock;

class UProgressBar;

// The HUD's logic. WBP_HUD (a Widget Blueprint) is its child and holds the layout.

UCLASS(Abstract)

class PRC07_API UHeroHUDWidget : public UUserWidget

{

	GENERATED_BODY()

protected:

	virtual void NativeConstruct() override;

	// BindWidget: WBP_HUD must have widgets with exactly these names.

	UPROPERTY(meta = (BindWidget))

	TObjectPtr<UTextBlock> ScoreText;

	UPROPERTY(meta = (BindWidget))

	TObjectPtr<UProgressBar> HealthBar;

private:

	UFUNCTION()

	void HandleScoreChanged(int32 NewScore);

	UFUNCTION()

	void HandleHealthChanged(float NewHealth, float NewMaxHealth);
};