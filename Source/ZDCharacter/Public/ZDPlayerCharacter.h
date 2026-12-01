#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ZDPlayerCharacter.generated.h"

class UCameraComponent;
class UBlendSpace;
class USkeletalMeshComponent;

/** Local first-person mannequin with speed-driven locomotion. */
UCLASS()
class ZDCHARACTER_API AZDPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AZDPlayerCharacter();

    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "0.0"))
    float WalkSpeed = 450.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "0.0"))
    float SprintSpeed = 750.0f;

    UPROPERTY(VisibleAnywhere, Category = "First Person")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(VisibleAnywhere, Category = "First Person")
    TObjectPtr<USkeletalMeshComponent> FirstPersonMesh;

    UPROPERTY(VisibleDefaultsOnly, Category = "First Person|Animation")
    TObjectPtr<UBlendSpace> LocomotionBlendSpace;

    FTimerHandle LocomotionTimer;
    bool bSprintHeld = false;
    int32 SpeedAxisIndex = 1;
    float WalkBlendSpeed = 200.0f;
    float JogBlendSpeed = 500.0f;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartJump();
    void StopJump();
    void StartSprint();
    void StopSprint();
    void UpdateLocomotion();
};
