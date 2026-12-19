#include "PrisonCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

APrisonCharacter::APrisonCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(34.0f, 88.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->JumpZVelocity = 420.0f;
	GetCharacterMovement()->GravityScale = 1.0f;

	// 第三人称：相机在角色身后，背身持枪视角
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 380.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SocketOffset = FVector(0.0f, 45.0f, 60.0f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	FollowCamera->FieldOfView = 75.0f;

	// 武器骨架网格（运行时可加载 M416）
	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	WeaponMesh->SetupAttachment(GetMesh(), TEXT("hand_r"));
	WeaponMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
}

void APrisonCharacter::BeginPlay()
{
	Super::BeginPlay();
	ApplyStanceSpeed();
}

void APrisonCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 触屏摇杆驱动的移动
	if (TouchMoveAxis.SizeSquared() > 0.01f)
	{
		MoveForward(TouchMoveAxis.Y);
		MoveRight(TouchMoveAxis.X);
	}
	if (TouchLookAxis.SizeSquared() > 0.01f)
	{
		Turn(TouchLookAxis.X);
		LookUp(TouchLookAxis.Y);
	}

	UpdateAnimationState();
}

void APrisonCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &APrisonCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &APrisonCharacter::MoveRight);
	PlayerInputComponent->BindAxis("Turn", this, &APrisonCharacter::Turn);
	PlayerInputComponent->BindAxis("LookUp", this, &APrisonCharacter::LookUp);

	PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &APrisonCharacter::Fire);
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
	PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &APrisonCharacter::StartSprint);
	PlayerInputComponent->BindAction("Sprint", IE_Released, this, &APrisonCharacter::StopSprint);
	PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &APrisonCharacter::ToggleCrouch);
	PlayerInputComponent->BindAction("Prone", IE_Pressed, this, &APrisonCharacter::ToggleProne);
}

void APrisonCharacter::MoveForward(float Value)
{
	if (Controller && FMath::Abs(Value) > 0.01f)
	{
		const FRotator YawRot(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		const FVector Dir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		AddMovementInput(Dir, Value);
	}
}

void APrisonCharacter::MoveRight(float Value)
{
	if (Controller && FMath::Abs(Value) > 0.01f)
	{
		const FRotator YawRot(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		const FVector Dir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
		AddMovementInput(Dir, Value);
	}
}

void APrisonCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}

void APrisonCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}

void APrisonCharacter::StartSprint()
{
	bSprinting = true;
	ApplyStanceSpeed();
}

void APrisonCharacter::StopSprint()
{
	bSprinting = false;
	ApplyStanceSpeed();
}

void APrisonCharacter::SetStance(EStance NewStance)
{
	CurrentStance = NewStance;
	ApplyStanceSpeed();

	float CapsuleHalfHeight = 88.0f;
	switch (CurrentStance)
	{
	case EStance::Stand:  CapsuleHalfHeight = 88.0f; break;
	case EStance::Crouch: CapsuleHalfHeight = 60.0f; break;
	case EStance::Prone:  CapsuleHalfHeight = 34.0f; break;
	}
	GetCapsuleComponent()->SetCapsuleHalfHeight(CapsuleHalfHeight, true);
}

void APrisonCharacter::ToggleCrouch()
{
	SetStance(CurrentStance == EStance::Crouch ? EStance::Stand : EStance::Crouch);
}

void APrisonCharacter::ToggleProne()
{
	SetStance(CurrentStance == EStance::Prone ? EStance::Stand : EStance::Prone);
}

void APrisonCharacter::ApplyStanceSpeed()
{
	float TargetSpeed = WalkSpeed;
	switch (CurrentStance)
	{
	case EStance::Stand:  TargetSpeed = bSprinting ? RunSpeed : WalkSpeed; break;
	case EStance::Crouch: TargetSpeed = CrouchSpeed; break;
	case EStance::Prone:  TargetSpeed = ProneSpeed; break;
	}
	GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;
}

float APrisonCharacter::GetCurrentSpeed() const
{
	return GetCharacterMovement()->MaxWalkSpeed;
}

void APrisonCharacter::SetMoveAxis(FVector2D Axis)
{
	TouchMoveAxis = Axis;
}

void APrisonCharacter::SetLookAxis(FVector2D Axis)
{
	TouchLookAxis = Axis;
}

void APrisonCharacter::Fire()
{
	// 射线开火（精简版：无弹道物理，仅命中检测）
	if (!Controller) return;
	FVector Start = FollowCamera->GetComponentLocation();
	FVector Forward = FollowCamera->GetForwardVector();
	FVector End = Start + Forward * 5000.0f;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		DrawDebugPoint(GetWorld(), Hit.ImpactPoint, 12.0f, FColor::Red, false, 0.5f);
		UE_LOG(LogTemp, Log, TEXT("命中: %s"), *Hit.GetActor()->GetName());
	}
}

void APrisonCharacter::UpdateAnimationState()
{
	// 预留：动画蓝图根据速度/姿态切换 idle/walk/run
	// 精简版用 CharacterMovement 速度驱动 BlendSpace
}
