#include "PrisonGameMode.h"
#include "PrisonCharacter.h"
#include "Engine/DirectionalLight.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

APrisonGameMode::APrisonGameMode()
{
	DefaultPawnClass = APrisonCharacter::StaticClass();
}

void APrisonGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (!SunLight)
	{
		TArray<AActor*> Lights;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADirectionalLight::StaticClass(), Lights);
		if (Lights.Num() > 0)
		{
			SunLight = Cast<ADirectionalLight>(Lights[0]);
		}
	}
}

void APrisonGameMode::UpdateDayNight(float Delta)
{
	if (!SunLight) return;

	ElapsedTime += Delta;
	float Angle = (ElapsedTime / DayLengthSeconds) * 360.0f;
	FRotator SunRot = FRotator(-Angle, 0.0f, 0.0f);
	SunLight->SetActorRotation(SunRot);
}
