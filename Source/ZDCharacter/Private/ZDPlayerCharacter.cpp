#include "ZDPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Math/RotationMatrix.h"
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

    // ACharacter owns a skeletal mesh component, but the demo loads no skeleton or animation.
    GetMesh()->SetHiddenInGame(true);
    GetMesh()->SetCastShadow(false);

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->SetFieldOfView(90.0f);

    // Engine basic shapes are shared assets: no character pack, skeletal mesh, or animation is loaded.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    auto ConfigureLimb = [](UStaticMeshComponent* Limb, UStaticMesh* ShapeMesh, USceneComponent* Parent,
        const FVector& Location, const FRotator& Rotation, const FVector& Scale)
    {
        Limb->SetupAttachment(Parent);
        Limb->SetStaticMesh(ShapeMesh);
        Limb->SetRelativeLocationAndRotation(Location, Rotation);
        Limb->SetRelativeScale3D(Scale);
        Limb->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Limb->SetGenerateOverlapEvents(false);
        Limb->SetCastShadow(false);
        Limb->SetOnlyOwnerSee(true);
    };

    LeftArm = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftArm"));
    RightArm = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightArm"));
    LeftHand = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftHand"));
    RightHand = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightHand"));
    LeftLeg = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftLeg"));
    RightLeg = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightLeg"));

    ConfigureLimb(LeftArm, CylinderMesh.Object, FirstPersonCamera,
        FVector(28.0f, -20.0f, -33.0f), FRotator(65.0f, 0.0f, 0.0f), FVector(0.09f, 0.09f, 0.55f));
    ConfigureLimb(RightArm, CylinderMesh.Object, FirstPersonCamera,
        FVector(28.0f, 20.0f, -33.0f), FRotator(65.0f, 0.0f, 0.0f), FVector(0.09f, 0.09f, 0.55f));
    ConfigureLimb(LeftHand, SphereMesh.Object, FirstPersonCamera,
        FVector(53.0f, -20.0f, -21.0f), FRotator::ZeroRotator, FVector(0.14f, 0.12f, 0.11f));
    ConfigureLimb(RightHand, SphereMesh.Object, FirstPersonCamera,
        FVector(53.0f, 20.0f, -21.0f), FRotator::ZeroRotator, FVector(0.14f, 0.12f, 0.11f));
    ConfigureLimb(LeftLeg, CylinderMesh.Object, GetCapsuleComponent(),
        FVector(12.0f, -15.0f, -43.0f), FRotator::ZeroRotator, FVector(0.13f, 0.13f, 0.72f));
    ConfigureLimb(RightLeg, CylinderMesh.Object, GetCapsuleComponent(),
        FVector(12.0f, 15.0f, -43.0f), FRotator::ZeroRotator, FVector(0.13f, 0.13f, 0.72f));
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
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AZDPlayerCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}
