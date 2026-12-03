#include "HeroHUDWidget.h"

#include "Components/TextBlock.h"

#include "Components/ProgressBar.h"

#include "HeroCharacter.h"

void UHeroHUDWidget::NativeConstruct()

{

	Super::NativeConstruct();

	if (AHeroCharacter* Hero = Cast<AHeroCharacter>(GetOwningPlayerPawn()))

	{

		// Listen to the hero, then show the values it has right now.

		Hero->OnScoreChanged.AddDynamic(this, &UHeroHUDWidget::HandleScoreChanged);

		Hero->OnHealthChanged.AddDynamic(this, &UHeroHUDWidget::HandleHealthChanged);

		HandleScoreChanged(Hero->GetScore());

		HandleHealthChanged(Hero->GetHealth(), Hero->GetMaxHealth());

	}

}

void UHeroHUDWidget::HandleScoreChanged(int32 NewScore)

{

	ScoreText->SetText(FText::Format(NSLOCTEXT("HUD", "Score", "Score: {0}"),

		FText::AsNumber(NewScore)));

}

void UHeroHUDWidget::HandleHealthChanged(float NewHealth, float NewMaxHealth)

{

	const float Percent = NewMaxHealth > 0.f ? NewHealth / NewMaxHealth : 0.f;

	HealthBar->SetPercent(Percent);

	// Green when full, red when low: feedback the player sees at a glance.

	HealthBar->SetFillColorAndOpacity(

		FLinearColor::LerpUsingHSV(FLinearColor::Red, FLinearColor::Green, Percent));

}