
#include "AircraftPawn.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"

#include "Engine/Engine.h"

#include <cmath>

// ========================================
// Constructor
// ========================================

AAircraftPawn::AAircraftPawn()
{
    PrimaryActorTick.bCanEverTick = true;

    // Collision root
    AircraftCollision = CreateDefaultSubobject<UBoxComponent>(
        TEXT("AircraftCollision")
    );

    SetRootComponent(AircraftCollision);

    AircraftCollision->SetBoxExtent(
        FVector(400.0, 250.0, 100.0)
    );

    // Temporarily disable collision while
    // testing the 6-DOF flight simulation
    AircraftCollision->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    // Visual aircraft
    AircraftMesh = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("AircraftMesh")
    );

    AircraftMesh->SetupAttachment(AircraftCollision);

    AircraftMesh->SetSimulatePhysics(false);
    AircraftMesh->SetEnableGravity(false);

    AircraftMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    // Camera spring arm
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(
        TEXT("SpringArm")
    );

    SpringArm->SetupAttachment(AircraftMesh);

    SpringArm->TargetArmLength = 600.0f;
    SpringArm->bEnableCameraLag = true;
    SpringArm->CameraLagSpeed = 7.0f;
    SpringArm->bDoCollisionTest = false;

    // Follow camera
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(
        TEXT("FollowCamera")
    );

    FollowCamera->SetupAttachment(
        SpringArm,
        USpringArmComponent::SocketName
    );
}

// ========================================
// BeginPlay
// ========================================

void AAircraftPawn::BeginPlay()
{
    Super::BeginPlay();

    StartingLocation = GetActorLocation();

    InitialX = Physics.X;
    InitialY = Physics.Y;
    InitialZ = Physics.Z;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16: BeginPlay executed")
    );
}

// ========================================
// Activate Enhanced Input
// ========================================

void AAircraftPawn::PawnClientRestart()
{
    Super::PawnClientRestart();

    APlayerController* PC =
        Cast<APlayerController>(GetController());

    if (!PC)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("F16: No player controller")
        );
        return;
    }

    ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();

    if (!LocalPlayer)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("F16: No local player")
        );
        return;
    }

    UEnhancedInputLocalPlayerSubsystem* Subsystem =
        LocalPlayer->GetSubsystem<
        UEnhancedInputLocalPlayerSubsystem>();

    if (!Subsystem || !AircraftMappingContext)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("F16: Input mapping missing")
        );
        return;
    }

    Subsystem->AddMappingContext(
        AircraftMappingContext,
        0
    );

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16: INPUT MAPPING ACTIVATED")
    );
}

// ========================================
// Bind input actions
// ========================================

void AAircraftPawn::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(
        PlayerInputComponent
    );

    UEnhancedInputComponent* EnhancedInput =
        Cast<UEnhancedInputComponent>(
            PlayerInputComponent
        );

    if (!EnhancedInput)
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT("F16: Enhanced Input Component missing")
        );
        return;
    }

    // Roll
    if (RollAction)
    {
        EnhancedInput->BindAction(
            RollAction,
            ETriggerEvent::Triggered,
            this,
            &AAircraftPawn::RollInput
        );

        EnhancedInput->BindAction(
            RollAction,
            ETriggerEvent::Completed,
            this,
            &AAircraftPawn::RollInput
        );

        EnhancedInput->BindAction(
            RollAction,
            ETriggerEvent::Canceled,
            this,
            &AAircraftPawn::RollInput
        );
    }

    // Pitch
    if (PitchAction)
    {
        EnhancedInput->BindAction(
            PitchAction,
            ETriggerEvent::Triggered,
            this,
            &AAircraftPawn::PitchInput
        );

        EnhancedInput->BindAction(
            PitchAction,
            ETriggerEvent::Completed,
            this,
            &AAircraftPawn::PitchInput
        );

        EnhancedInput->BindAction(
            PitchAction,
            ETriggerEvent::Canceled,
            this,
            &AAircraftPawn::PitchInput
        );
    }

    // Yaw
    if (YawAction)
    {
        EnhancedInput->BindAction(
            YawAction,
            ETriggerEvent::Triggered,
            this,
            &AAircraftPawn::YawInput
        );

        EnhancedInput->BindAction(
            YawAction,
            ETriggerEvent::Completed,
            this,
            &AAircraftPawn::YawInput
        );

        EnhancedInput->BindAction(
            YawAction,
            ETriggerEvent::Canceled,
            this,
            &AAircraftPawn::YawInput
        );
    }

    // Idle thrust
    if (ThrottleIdleAction)
    {
        EnhancedInput->BindAction(
            ThrottleIdleAction,
            ETriggerEvent::Started,
            this,
            &AAircraftPawn::SetThrottleIdle
        );
    }

    // Military thrust
    if (ThrottleMilAction)
    {
        EnhancedInput->BindAction(
            ThrottleMilAction,
            ETriggerEvent::Started,
            this,
            &AAircraftPawn::SetThrottleMil
        );
    }

    // Maximum thrust
    if (ThrottleMaxAction)
    {
        EnhancedInput->BindAction(
            ThrottleMaxAction,
            ETriggerEvent::Started,
            this,
            &AAircraftPawn::SetThrottleMax
        );
    }

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16: Input bindings initialized")
    );

    if (!RollAction || !PitchAction || !YawAction)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("F16: One or more flight input actions are unassigned")
        );
    }
}

// ========================================
// Aircraft control inputs
// ========================================

void AAircraftPawn::RollInput(
    const FInputActionValue& Value)
{
    delta_a = Value.Get<float>() * 20.0f;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16 ROLL: %.2f"),
        delta_a
    );
}

void AAircraftPawn::PitchInput(
    const FInputActionValue& Value)
{
    delta_h = Value.Get<float>() * 25.0f;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16 PITCH: %.2f"),
        delta_h
    );
}

void AAircraftPawn::YawInput(
    const FInputActionValue& Value)
{
    delta_r = Value.Get<float>() * 30.0f;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16 YAW: %.2f"),
        delta_r
    );
}

// ========================================
// Throttle controls
// ========================================

void AAircraftPawn::SetThrottleIdle()
{
    Physics.throttle = Throttlemode::idle;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16 THROTTLE: IDLE")
    );
}

void AAircraftPawn::SetThrottleMil()
{
    Physics.throttle = Throttlemode::mil;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16 THROTTLE: MIL")
    );
}

void AAircraftPawn::SetThrottleMax()
{
    Physics.throttle = Throttlemode::max;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("F16 THROTTLE: MAX")
    );
}

// ========================================
// Update aircraft position
// ========================================

void AAircraftPawn::UpdateAircraftTransform()
{
    constexpr double CmPerMeter = 100.0;

    // Convert NED position to Unreal position
    const double dX = Physics.X - InitialX;
    const double dY = Physics.Y - InitialY;
    const double dZ = Physics.Z - InitialZ;

    const FVector NewPosition =
        StartingLocation + FVector(
            dX * CmPerMeter,
            dY * CmPerMeter,
            -dZ * CmPerMeter
        );

    // Convert aerospace Euler angles (radians)
    // into Unreal Engine rotation (degrees)
    const float RollDegrees =
        FMath::RadiansToDegrees(Physics.phi);

    const float PitchDegrees =
        FMath::RadiansToDegrees(Physics.theta);

    const float YawDegrees =
        FMath::RadiansToDegrees(Physics.psi);

    // Unreal FRotator order: Pitch, Yaw, Roll
    const FRotator NewRotation(
        PitchDegrees,
        YawDegrees,
        RollDegrees
    );

    SetActorLocationAndRotation(
        NewPosition,
        NewRotation,
        false
    );
}


// Aircraft simulation Tick

void AAircraftPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bSimulationEnabled || DeltaTime <= 0.0f)
    {
        return;
    }

    // Send pilot control inputs to physics
    Physics.delta_a = delta_a;
    Physics.delta_h = delta_h;
    Physics.delta_r = delta_r;

    // Fixed-step physics integration
    constexpr double FixedStep = 0.005;

    TimeAccumulator += FMath::Min(
        static_cast<double>(DeltaTime),
        0.05
    );

    while (TimeAccumulator >= FixedStep)
    {
        Physics.UpdateAircraft();
        Physics.IntegrateStates(FixedStep);

        TimeAccumulator -= FixedStep;
    }

    // Check for non-finite simulation states
    if (!std::isfinite(Physics.X) ||
        !std::isfinite(Physics.Y) ||
        !std::isfinite(Physics.Z) ||
        !std::isfinite(Physics.phi) ||
        !std::isfinite(Physics.theta) ||
        !std::isfinite(Physics.psi))
    {
        bSimulationEnabled = false;

        UE_LOG(
            LogTemp,
            Error,
            TEXT("F16: Invalid flight physics state")
        );

        return;
    }

  
    UpdateAircraftTransform();

    // Display flight data on screen
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            1,
            0.0f,
            FColor::Green,
            FString::Printf(
                TEXT("Aileron: %.1f | Stabilator: %.1f | Rudder: %.1f"),
                delta_a,
                delta_h,
                delta_r
            )
        );

        GEngine->AddOnScreenDebugMessage(
            2,
            0.0f,
            FColor::Yellow,
            FString::Printf(
                TEXT("X: %.1f | Y: %.1f | Z: -%.1f"),
                Physics.X,
                Physics.Y,
                Physics.Z
            )
        );

        GEngine->AddOnScreenDebugMessage(
            3,
            0.0f,
            FColor::Cyan,
            FString::Printf(
                TEXT("Roll: %.1f | Pitch: %.1f | Yaw: %.1f"),
                FMath::RadiansToDegrees(Physics.phi),
                FMath::RadiansToDegrees(Physics.theta),
                FMath::RadiansToDegrees(Physics.psi)
            )
        );
    }
}
