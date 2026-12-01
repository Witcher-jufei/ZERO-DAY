#include "ZDPlayerCharacter.h"

#include "Animation/AnimSequence.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Animation/BlendSpace.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Math/RotationMatrix.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AZDPlayerCharacter::AZDPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = false;
    bUseControllerRotationYaw = true;

    GetCapsuleComponent()->InitCapsuleSize(34.0f, 88.0f);
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 420.0f;
    GetCharacterMovement()->AirControl = 0.2f;

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMesh(
        TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
    static ConstructorHelpers::FObjectFinder<UBlendSpace> UnarmedLocomotion(
        TEXT("/Game/Characters/Mannequins/Anims/Unarmed/BS_Idle_Walk_Run.BS_Idle_Walk_Run"));
    static ConstructorHelpers::FClassFinder<UAnimInstance> FirstPersonAnimation(
        TEXT("/Game/FirstPerson/Anims/ABP_FP_Copy"));

    if (CharacterMesh.Succeeded())
    {
        GetMesh()->SetSkeletalMeshAsset(CharacterMesh.Object);
    }
    LocomotionBlendSpace = UnarmedLocomotion.Object;
    GetMesh()->SetRelativeLocation(FVector(-20.0f, 0.0f, -96.0f));
    GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
    GetMesh()->SetOwnerNoSee(true);
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetMesh()->SetCastShadow(false);
    GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;

    FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonMesh"));
    FirstPersonMesh->SetupAttachment(GetMesh());
    if (CharacterMesh.Succeeded())
    {
        FirstPersonMesh->SetSkeletalMeshAsset(CharacterMesh.Object);
    }
    if (FirstPersonAnimation.Succeeded())
    {
        FirstPersonMesh->SetAnimInstanceClass(FirstPersonAnimation.Class);
    }
    FirstPersonMesh->SetOnlyOwnerSee(true);
    FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
    FirstPersonMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    FirstPersonMesh->SetCastShadow(false);

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(FirstPersonMesh, TEXT("head"));
    FirstPersonCamera->SetRelativeLocationAndRotation(
        FVector(2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->SetFieldOfView(90.0f);
    FirstPersonCamera->bEnableFirstPersonFieldOfView = true;
    FirstPersonCamera->bEnableFirstPersonScale = true;
    FirstPersonCamera->FirstPersonFieldOfView = 70.0f;
    FirstPersonCamera->FirstPersonScale = 0.6f;

}

void AZDPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (!LocomotionBlendSpace)
    {
        UE_LOG(LogTemp, Error, TEXT("First-person locomotion blend space is missing"));
        return;
    }

    const FBlendParameter& FirstAxis = LocomotionBlendSpace->GetBlendParameter(0);
    SpeedAxisIndex = FirstAxis.DisplayName.Contains(TEXT("Speed"), ESearchCase::IgnoreCase) ? 0 : 1;
    const FBlendParameter& SpeedAxis = LocomotionBlendSpace->GetBlendParameter(SpeedAxisIndex);
    WalkBlendSpeed = SpeedAxis.Max * 0.5f;
    JogBlendSpeed = SpeedAxis.Max;

    for (const FBlendSample& Sample : LocomotionBlendSpace->GetBlendSamples())
    {
        if (Sample.Animation)
        {
            const FString Name = Sample.Animation->GetName();
            if (Name == TEXT("MF_Unarmed_Walk_Fwd"))
            {
                WalkBlendSpeed = Sample.SampleValue[SpeedAxisIndex];
            }
            else if (Name == TEXT("MF_Unarmed_Jog_Fwd"))
            {
                JogBlendSpeed = Sample.SampleValue[SpeedAxisIndex];
            }
        }
    }

    UE_LOG(LogTemp, Display, TEXT("Mannequin locomotion ready: mesh=%s, speed axis=%s, walk=%.1f, jog=%.1f"),
        *GetNameSafe(GetMesh()->GetSkeletalMeshAsset()), *SpeedAxis.DisplayName,
        WalkBlendSpeed, JogBlendSpeed);

    GetMesh()->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    GetMesh()->SetAnimation(LocomotionBlendSpace);
    GetMesh()->Play(true);
    UpdateLocomotion();
    GetWorldTimerManager().SetTimer(LocomotionTimer, this, &AZDPlayerCharacter::UpdateLocomotion, 0.05f, true);

}

void AZDPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AZDPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AZDPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AZDPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AZDPlayerCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &AZDPlayerCharacter::StartJump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &AZDPlayerCharacter::StopJump);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AZDPlayerCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AZDPlayerCharacter::StopSprint);
}

void AZDPlayerCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AZDPlayerCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AZDPlayerCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void AZDPlayerCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AZDPlayerCharacter::StartJump()
{
    Jump();
}

void AZDPlayerCharacter::StopJump()
{
    StopJumping();
}

void AZDPlayerCharacter::StartSprint()
{
    bSprintHeld = true;
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AZDPlayerCharacter::StopSprint()
{
    bSprintHeld = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AZDPlayerCharacter::UpdateLocomotion()
{
    UAnimSingleNodeInstance* Animation = GetMesh()->GetSingleNodeInstance();
    if (!Animation)
    {
        return;
    }

    const FVector Velocity = GetCharacterMovement()->Velocity;
    const float GroundSpeed = Velocity.Size2D();
    const float MaxMovementSpeed = bSprintHeld ? SprintSpeed : WalkSpeed;
    const float TargetAnimationSpeed = bSprintHeld ? JogBlendSpeed : WalkBlendSpeed;
    const float AnimationSpeed = TargetAnimationSpeed * FMath::Clamp(GroundSpeed / MaxMovementSpeed, 0.0f, 1.0f);
    const FVector LocalVelocity = GetActorTransform().InverseTransformVectorNoScale(Velocity);
    const float Direction = GroundSpeed > 1.0f
        ? FMath::RadiansToDegrees(FMath::Atan2(LocalVelocity.Y, LocalVelocity.X))
        : 0.0f;

    FVector BlendInput = FVector::ZeroVector;
    BlendInput[SpeedAxisIndex] = AnimationSpeed;
    BlendInput[1 - SpeedAxisIndex] = Direction;
    Animation->SetBlendSpacePosition(BlendInput);
}
