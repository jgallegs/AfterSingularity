#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "ASExplorerCharacter.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USceneComponent;

UCLASS(Blueprintable)
class AFTERSINGULARITY_API AASExplorerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AASExplorerCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void Jump() override;
	virtual void StopJumping() override;

protected:
	virtual void BeginPlay() override;
	virtual bool CanJumpInternal_Implementation() const override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "After Singularity|Camera")
	TObjectPtr<USceneComponent> CameraRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "After Singularity|Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "After Singularity|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "After Singularity|Input")
	TObjectPtr<UInputMappingContext> MouseLookMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "After Singularity|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "After Singularity|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "After Singularity|Input")
	TObjectPtr<UInputAction> MouseLookAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Movement", meta = (ClampMin = "0"))
	float WalkSpeed = 320.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Movement", meta = (ClampMin = "0"))
	float SprintSpeed = 560.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Movement", meta = (ClampMin = "0"))
	float MovementAcceleration = 900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Movement", meta = (ClampMin = "0"))
	float BrakingDeceleration = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Movement", meta = (ClampMin = "0"))
	float MovementGroundFriction = 5.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "60", ClampMax = "120"))
	float BaseFOV = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera")
	float CameraHeight = 72.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float WalkBobAmplitude = 1.45f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float SprintBobAmplitude = 2.55f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float WalkBobFrequency = 7.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float SprintBobFrequency = 11.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float IdleBreathAmplitude = 0.75f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float IdleBreathFrequency = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float LateralSwayAmount = 1.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float LateralTiltDegrees = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "1"))
	float LookSmoothingSpeed = 38.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float ForwardSprintLeanAmount = 1.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float AccelerationSwayAmount = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float BreathingPitchDegrees = 0.38f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float WalkCameraRollDegrees = 0.22f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float SprintCameraRollDegrees = 0.42f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float StepImpactAmount = 0.28f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float SprintStepImpactAmount = 0.55f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float LookLeanAmount = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float CameraSettleSpeed = 8.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "After Singularity|Camera", meta = (ClampMin = "0"))
	float SprintTransitionSpeed = 4.2f;

private:
	float BobTime = 0.0f;
	float IdleBreathTime = 0.0f;
	float MovementIntensity = 0.0f;
	float SprintBlend = 0.0f;
	float StepImpact = 0.0f;
	float LastStepWave = 0.0f;
	bool bWantsToSprint = false;
	FVector2D PendingLookInput = FVector2D::ZeroVector;
	FVector2D SmoothedLookInput = FVector2D::ZeroVector;
	FVector2D LastAppliedLookInput = FVector2D::ZeroVector;
	FVector PreviousHorizontalVelocity = FVector::ZeroVector;
	FVector CameraVelocityLag = FVector::ZeroVector;
	FVector SmoothedCameraOffset = FVector::ZeroVector;
	FRotator SmoothedCameraRotation = FRotator::ZeroRotator;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartSprint();
	void StopSprint();
	void UpdateSprintIntent();
	void ApplySmoothedLook(float DeltaSeconds);
	void ApplyMovementSettings();
	void UpdateCameraMotion(float DeltaSeconds);
};
