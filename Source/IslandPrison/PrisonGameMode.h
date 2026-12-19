#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PrisonGameMode.generated.h"

UCLASS()
class ISLANDPRISON_API APrisonGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APrisonGameMode();

	virtual void BeginPlay() override;

	// 昼夜循环（精简版）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World")
	float DayLengthSeconds = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World")
	class ADirectionalLight* SunLight;

private:
	float ElapsedTime = 0.0f;
	void UpdateDayNight(float Delta);
};
