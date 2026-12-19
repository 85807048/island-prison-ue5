#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PrisonCharacter.generated.h"

UENUM(BlueprintType)
enum class EStance : uint8
{
	Stand,
	Crouch,
	Prone
};

UCLASS()
class ISLANDPRISON_API APrisonCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APrisonCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// ---- 移动 ----
	UFUNCTION(BlueprintCallable) void MoveForward(float Value);
	UFUNCTION(BlueprintCallable) void MoveRight(float Value);
	UFUNCTION(BlueprintCallable) void Turn(float Value);
	UFUNCTION(BlueprintCallable) void LookUp(float Value);

	// ---- 姿态 ----
	UFUNCTION(BlueprintCallable) void StartSprint();
	UFUNCTION(BlueprintCallable) void StopSprint();
	UFUNCTION(BlueprintCallable) void SetStance(EStance NewStance);
	UFUNCTION(BlueprintCallable) void ToggleCrouch();
	UFUNCTION(BlueprintCallable) void ToggleProne();

	// ---- 触屏摇杆（供 HUD/移动端调用）----
	UFUNCTION(BlueprintCallable) void SetMoveAxis(FVector2D Axis);
	UFUNCTION(BlueprintCallable) void SetLookAxis(FVector2D Axis);

	// ---- 开火 ----
	UFUNCTION(BlueprintCallable) void Fire();

	// ---- 状态查询 ----
	UFUNCTION(BlueprintPure) EStance GetStance() const { return CurrentStance; }
	UFUNCTION(BlueprintPure) float GetCurrentSpeed() const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	class UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
	class USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float WalkSpeed = 260.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float RunSpeed = 520.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float CrouchSpeed = 170.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float ProneSpeed = 95.0f;

private:
	EStance CurrentStance = EStance::Stand;
	bool bSprinting = false;
	FVector2D TouchMoveAxis = FVector2D::ZeroVector;
	FVector2D TouchLookAxis = FVector2D::ZeroVector;

	void ApplyStanceSpeed();
	void UpdateAnimationState();
};
