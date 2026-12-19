#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PrisonPlayerController.generated.h"

UCLASS()
class ISLANDPRISON_API APrisonPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	APrisonPlayerController();

	virtual void BeginPlay() override;

	// 触屏 UI 引用（运行时动态创建）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<class UUserWidget> MobileHUDClass;

	UPROPERTY(BlueprintReadOnly, Category="UI")
	class UUserWidget* MobileHUD;
};
