#include "ASExplorerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputMappingContext.h"

AASExplorerCharacter::AASExplorerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(34.0f, 88.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	GetMesh()->SetVisibility(false, true);
	GetMesh()->SetHiddenInGame(true, true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	CameraRoot = CreateDefaultSubobject<USceneComponent>(TEXT("CameraRoot"));
	CameraRoot->SetupAttachment(GetCapsuleComponent());
	CameraRoot->SetRelativeLocation(FVector(0.0f, 0.0f, CameraHeight));
	CameraRoot->SetUsingAbsoluteRotation(false);

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(CameraRoot);
	FirstPersonCamera->SetRelativeLocation(FVector::ZeroVector);
	FirstPersonCamera->SetRelativeRotation(FRotator::ZeroRotator);
	FirstPersonCamera->bUsePawnControlRotation = true;
	FirstPersonCamera->FieldOfView = BaseFOV;

	static ConstructorHelpers::FObjectFinder<UInputMappingContext> MappingContextFinder(TEXT("/Game/Input/IMC_Default.IMC_Default"));
	if (MappingContextFinder.Succeeded())
	{
		DefaultMappingContext = MappingContextFinder.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputMappingContext> MouseMappingContextFinder(TEXT("/Game/Input/IMC_MouseLook.IMC_MouseLook"));
	if (MouseMappingContextFinder.Succeeded())
	{
		MouseLookMappingContext = MouseMappingContextFinder.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> MoveActionFinder(TEXT("/Game/Input/Actions/IA_Move.IA_Move"));
	if (MoveActionFinder.Succeeded())
	{
		MoveAction = MoveActionFinder.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> LookActionFinder(TEXT("/Game/Input/Actions/IA_Look.IA_Look"));
	if (LookActionFinder.Succeeded())
	{
		LookAction = LookActionFinder.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> MouseLookActionFinder(TEXT("/Game/Input/Actions/IA_MouseLook.IA_MouseLook"));
	if (MouseLookActionFinder.Succeeded())
	{
		MouseLookAction = MouseLookActionFinder.Object;
	}

	ApplyMovementSettings();
}

void AASExplorerCharacter::BeginPlay()
{
	Super::BeginPlay();

	GetMesh()->SetVisibility(false, true);
	GetMesh()->SetHiddenInGame(true, true);
	ApplyMovementSettings();

	if (FirstPersonCamera)
	{
		FirstPersonCamera->SetFieldOfView(BaseFOV);
		FirstPersonCamera->SetRelativeLocation(FVector::ZeroVector);
		FirstPersonCamera->SetRelativeRotation(FRotator::ZeroRotator);
		FirstPersonCamera->ClearAdditiveOffset();
		FirstPersonCamera->PostProcessSettings.bOverride_VignetteIntensity = true;
		FirstPersonCamera->PostProcessSettings.bOverride_MotionBlurAmount = true;
		FirstPersonCamera->PostProcessSettings.VignetteIntensity = 0.32f;
		FirstPersonCamera->PostProcessSettings.MotionBlurAmount = 0.03f;
	}
	if (CameraRoot)
	{
		CameraRoot->SetRelativeLocation(FVector(0.0f, 0.0f, CameraHeight));
		CameraRoot->SetRelativeRotation(FRotator::ZeroRotator);
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				Subsystem->ClearAllMappings();
				if (DefaultMappingContext)
				{
					Subsystem->AddMappingContext(DefaultMappingContext, 0);
				}
				if (MouseLookMappingContext)
				{
					Subsystem->AddMappingContext(MouseLookMappingContext, 1);
				}
			}
		}
	}
}

void AASExplorerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateSprintIntent();
	ApplySmoothedLook(DeltaSeconds);

	const float TargetSprintBlend = bWantsToSprint ? 1.0f : 0.0f;
	SprintBlend = FMath::FInterpTo(SprintBlend, TargetSprintBlend, DeltaSeconds, SprintTransitionSpeed);
	const float TargetSpeed = FMath::Lerp(WalkSpeed, SprintSpeed, SprintBlend);
	GetCharacterMovement()->MaxWalkSpeed = FMath::FInterpTo(GetCharacterMovement()->MaxWalkSpeed, TargetSpeed, DeltaSeconds, 6.5f);
	UpdateCameraMotion(DeltaSeconds);
}

void AASExplorerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput)
	{
		return;
	}

	if (MoveAction)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AASExplorerCharacter::Move);
	}
	if (LookAction)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AASExplorerCharacter::Look);
	}
	if (MouseLookAction)
	{
		EnhancedInput->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AASExplorerCharacter::Look);
	}

	// Kept as a fallback for non-Enhanced Input contexts; Tick also polls Shift directly.
	PlayerInputComponent->BindKey(EKeys::LeftShift, IE_Pressed, this, &AASExplorerCharacter::StartSprint);
	PlayerInputComponent->BindKey(EKeys::LeftShift, IE_Released, this, &AASExplorerCharacter::StopSprint);
	PlayerInputComponent->BindKey(EKeys::RightShift, IE_Pressed, this, &AASExplorerCharacter::StartSprint);
	PlayerInputComponent->BindKey(EKeys::RightShift, IE_Released, this, &AASExplorerCharacter::StopSprint);
}

void AASExplorerCharacter::Jump()
{
}

void AASExplorerCharacter::StopJumping()
{
}

bool AASExplorerCharacter::CanJumpInternal_Implementation() const
{
	return false;
}

void AASExplorerCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (!Controller || MovementVector.IsNearlyZero())
	{
		return;
	}

	const FRotator ControlRotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.0f, ControlRotation.Yaw, 0.0f);
	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, MovementVector.Y);
	AddMovementInput(Right, MovementVector.X);
}

void AASExplorerCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxis = Value.Get<FVector2D>();
	if (!Controller || LookAxis.IsNearlyZero())
	{
		return;
	}

	PendingLookInput += LookAxis;
}

void AASExplorerCharacter::StartSprint()
{
	bWantsToSprint = true;
}

void AASExplorerCharacter::StopSprint()
{
	bWantsToSprint = false;
}

void AASExplorerCharacter::UpdateSprintIntent()
{
	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		bWantsToSprint = PC->IsInputKeyDown(EKeys::LeftShift) || PC->IsInputKeyDown(EKeys::RightShift);
	}
}

void AASExplorerCharacter::ApplySmoothedLook(float DeltaSeconds)
{
	if (!Controller)
	{
		PendingLookInput = FVector2D::ZeroVector;
		SmoothedLookInput = FVector2D::ZeroVector;
		return;
	}

	SmoothedLookInput = FMath::Vector2DInterpTo(SmoothedLookInput, PendingLookInput, DeltaSeconds, LookSmoothingSpeed);
	if (!SmoothedLookInput.IsNearlyZero(0.001f))
	{
		AddControllerYawInput(SmoothedLookInput.X);
		AddControllerPitchInput(SmoothedLookInput.Y);
	}
	LastAppliedLookInput = SmoothedLookInput;

	PendingLookInput = FVector2D::ZeroVector;
}

void AASExplorerCharacter::ApplyMovementSettings()
{
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->MaxWalkSpeed = WalkSpeed;
	Movement->MaxAcceleration = MovementAcceleration;
	Movement->BrakingDecelerationWalking = BrakingDeceleration;
	Movement->GroundFriction = MovementGroundFriction;
	Movement->JumpZVelocity = 0.0f;
	Movement->AirControl = 0.0f;
	Movement->bOrientRotationToMovement = false;
}

void AASExplorerCharacter::UpdateCameraMotion(float DeltaSeconds)
{
	if (!FirstPersonCamera || !CameraRoot)
	{
		return;
	}

	const FVector HorizontalVelocity(GetVelocity().X, GetVelocity().Y, 0.0f);
	const bool bMoving = HorizontalVelocity.SizeSquared() > FMath::Square(20.0f) && GetCharacterMovement()->IsMovingOnGround();
	const float ActiveSprintBlend = bMoving ? SprintBlend : 0.0f;
	const float Speed = HorizontalVelocity.Size();
	const float SpeedAlpha = FMath::Clamp(Speed / FMath::Max(SprintSpeed, 1.0f), 0.0f, 1.0f);
	const float TargetMovementIntensity = bMoving ? SpeedAlpha : 0.0f;
	MovementIntensity = FMath::FInterpTo(MovementIntensity, TargetMovementIntensity, DeltaSeconds, bMoving ? 5.5f : 3.0f);

	FirstPersonCamera->SetFieldOfView(BaseFOV);
	FirstPersonCamera->PostProcessSettings.VignetteIntensity = FMath::FInterpTo(
		FirstPersonCamera->PostProcessSettings.VignetteIntensity,
		0.32f,
		DeltaSeconds,
		4.0f);
	FirstPersonCamera->PostProcessSettings.MotionBlurAmount = FMath::FInterpTo(
		FirstPersonCamera->PostProcessSettings.MotionBlurAmount,
		0.03f,
		DeltaSeconds,
		4.0f);

	IdleBreathTime += DeltaSeconds * IdleBreathFrequency;
	if (bMoving)
	{
		const float Frequency = FMath::Lerp(WalkBobFrequency, SprintBobFrequency, ActiveSprintBlend);
		BobTime += DeltaSeconds * Frequency;
	}

	const FVector LocalVelocity = GetActorTransform().InverseTransformVectorNoScale(HorizontalVelocity);
	const FVector HorizontalAcceleration = (HorizontalVelocity - PreviousHorizontalVelocity) / FMath::Max(DeltaSeconds, 0.001f);
	const FVector LocalAcceleration = GetActorTransform().InverseTransformVectorNoScale(HorizontalAcceleration);
	PreviousHorizontalVelocity = HorizontalVelocity;

	const float StrafeAlpha = FMath::Clamp(LocalVelocity.Y / FMath::Max(SprintSpeed, 1.0f), -1.0f, 1.0f);
	const float AccelForward = FMath::Clamp(LocalAcceleration.X / FMath::Max(MovementAcceleration, 1.0f), -1.0f, 1.0f);
	const float AccelStrafe = FMath::Clamp(LocalAcceleration.Y / FMath::Max(MovementAcceleration, 1.0f), -1.0f, 1.0f);

	const float Amplitude = FMath::Lerp(WalkBobAmplitude, SprintBobAmplitude, ActiveSprintBlend) * MovementIntensity;
	const float StepWave = FMath::Sin(BobTime);
	const float FootfallWave = FMath::Abs(StepWave);
	if (bMoving && LastStepWave > 0.0f && StepWave <= 0.0f)
	{
		StepImpact = FMath::Max(StepImpact, FMath::Lerp(StepImpactAmount, SprintStepImpactAmount, ActiveSprintBlend));
	}
	LastStepWave = StepWave;
	StepImpact = FMath::FInterpTo(StepImpact, 0.0f, DeltaSeconds, FMath::Lerp(16.0f, 14.0f, ActiveSprintBlend));

	const float BobZ = bMoving ? ((FMath::Sin(BobTime * 2.0f) * 0.2f) - (FootfallWave * 0.26f)) * Amplitude - StepImpact : 0.0f;
	const float BobX = bMoving ? FMath::Sin(BobTime * 0.5f) * Amplitude * 0.22f : 0.0f;
	const float StepSway = bMoving ? FMath::Cos(BobTime * 0.5f) * Amplitude * 0.34f : 0.0f;

	const float BreathWave = FMath::Sin(IdleBreathTime);
	const float BreathSecondary = FMath::Sin(IdleBreathTime * 0.43f + 1.7f);
	const float BreathBlend = 1.0f - FMath::Clamp(MovementIntensity, 0.0f, 1.0f);
	const float BreathZ = BreathWave * IdleBreathAmplitude * BreathBlend;
	const float BreathX = FMath::Sin(IdleBreathTime * 0.31f + 0.9f) * IdleBreathAmplitude * 0.22f * BreathBlend;
	const float BreathY = BreathSecondary * IdleBreathAmplitude * 0.28f * BreathBlend;
	const float BreathPitch = BreathWave * BreathingPitchDegrees * BreathBlend;
	const float BreathRoll = BreathSecondary * BreathingPitchDegrees * 0.32f * BreathBlend;

	const FVector TargetLag(
		(-AccelForward * AccelerationSwayAmount) + (ForwardSprintLeanAmount * ActiveSprintBlend),
		(-AccelStrafe * AccelerationSwayAmount * 0.85f) + (StrafeAlpha * LateralSwayAmount),
		0.0f);
	CameraVelocityLag = FMath::VInterpTo(CameraVelocityLag, TargetLag, DeltaSeconds, CameraSettleSpeed);

	const float MovementRoll = bMoving ? FMath::Sin(BobTime) * FMath::Lerp(WalkCameraRollDegrees, SprintCameraRollDegrees, ActiveSprintBlend) * MovementIntensity : 0.0f;
	const float LookRoll = FMath::Clamp(-LastAppliedLookInput.X * LookLeanAmount, -LookLeanAmount, LookLeanAmount);
	const float LookPitch = FMath::Clamp(LastAppliedLookInput.Y * LookLeanAmount * 0.18f, -LookLeanAmount * 0.18f, LookLeanAmount * 0.18f);
	const float TargetPitch = BreathPitch + LookPitch + (-AccelForward * 0.16f) + (-0.22f * ActiveSprintBlend) + (StepImpact * -0.025f);
	const float TargetRoll = BreathRoll + LookRoll + MovementRoll + (-StrafeAlpha * LateralTiltDegrees) + (-AccelStrafe * 0.16f);
	const float TargetYaw = FMath::Clamp((StrafeAlpha * 0.12f) + (AccelStrafe * 0.04f), -0.22f, 0.22f);

	const FVector TargetLocation(
		BreathX + BobX + CameraVelocityLag.X,
		StepSway + BreathY + CameraVelocityLag.Y,
		BobZ + BreathZ);
	const FRotator TargetRotation(TargetPitch, TargetYaw, TargetRoll);

	CameraRoot->SetRelativeLocation(FMath::VInterpTo(CameraRoot->GetRelativeLocation(), FVector(0.0f, 0.0f, CameraHeight), DeltaSeconds, 12.0f));
	CameraRoot->SetRelativeRotation(FRotator::ZeroRotator);

	SmoothedCameraOffset = FMath::VInterpTo(SmoothedCameraOffset, TargetLocation, DeltaSeconds, CameraSettleSpeed);
	SmoothedCameraRotation = FMath::RInterpTo(SmoothedCameraRotation, TargetRotation, DeltaSeconds, CameraSettleSpeed);

	FirstPersonCamera->ClearAdditiveOffset();
	FirstPersonCamera->AddAdditiveOffset(FTransform(SmoothedCameraRotation, SmoothedCameraOffset), 0.0f);
}
