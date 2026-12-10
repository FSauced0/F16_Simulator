#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Physics/Aircraft_physics.h"
#include "InputActionValue.h"

#include "AircraftPawn.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UInputComponent;

UCLASS()
class F_16SIMULATOR_API AAircraftPawn : public APawn
{
    GENERATED_BODY()

public:

    AAircraftPawn();

    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(
        UInputComponent* PlayerInputComponent
    ) override;

    virtual void PawnClientRestart() override;

    // Aircraft control inputs (degrees)

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Aircraft Controls")
    float delta_r = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Aircraft Controls")
    float delta_a = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Aircraft Controls")
    float delta_h = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Aircraft")
    bool bSimulationEnabled = true;

    // Enhanced Input assets

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> AircraftMappingContext;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> RollAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> PitchAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> YawAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> ThrottleIdleAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> ThrottleMilAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> ThrottleMaxAction;

protected:

    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Collision")
    TObjectPtr<UBoxComponent> AircraftCollision;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Aircraft")
    TObjectPtr<UStaticMeshComponent> AircraftMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Camera")
    TObjectPtr<USpringArmComponent> SpringArm;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

private:

    // Independent 6-DOF C++ physics model
    AircraftPhysics Physics;

    // Starting reference position
    FVector StartingLocation = FVector::ZeroVector;

    double InitialX = 0.0;
    double InitialY = 0.0;
    double InitialZ = 0.0;

    // Fixed time step
    double TimeAccumulator = 0.0;

    // Position and orientation
    void UpdateAircraftTransform();

    // Keyboard callbacks
    void RollInput(const FInputActionValue& Value);
    void PitchInput(const FInputActionValue& Value);
    void YawInput(const FInputActionValue& Value);

    // Engine throttle callbacks
    void SetThrottleIdle();
    void SetThrottleMil();
    void SetThrottleMax();
};
