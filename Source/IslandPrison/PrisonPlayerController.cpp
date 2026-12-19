#include "PrisonPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "PrisonCharacter.h"

APrisonPlayerController::APrisonPlayerController()
{
	bShowMouseCursor = false;
}

void APrisonPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (MobileHUDClass)
	{
		MobileHUD = CreateWidget<UUserWidget>(this, MobileHUDClass);
		if (MobileHUD)
		{
			MobileHUD->AddToViewport();
		}
	}
}
