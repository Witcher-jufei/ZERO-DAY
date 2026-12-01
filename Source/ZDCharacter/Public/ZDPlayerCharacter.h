#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ZDPlayerCharacter.generated.h"

class UCameraComponent;
class UStaticMeshComponent;

/** Lightweight first-person character with local-only placeholder limbs. */
UCLASS()
class ZDCHARACTER_API AZDPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AZDPlayerCharacter();

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "0.0"))
    float WalkSpeed = 450.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "0.0"))
    float SprintSpeed = 750.0f;

    UPROPERTY(VisibleAnywhere, Category = "First Person")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(VisibleAnywhere, Category = "First Person|Placeholder Limbs")
    TObjectPtr<UStaticMeshComponent> LeftArm;

    UPROPERTY(VisibleAnywhere, Category = "First Person|Placeholder Limbs")
    TObjectPtr<UStaticMeshComponent> RightArm;

    UPROPERTY(VisibleAnywhere, Category = "First Person|Placeholder Limbs")
    TObjectPtr<UStaticMeshComponent> LeftHand;

    UPROPERTY(VisibleAnywhere, Category = "First Person|Placeholder Limbs")
    TObjectPtr<UStaticMeshComponent> RightHand;

    UPROPERTY(VisibleAnywhere, Category = "First Person|Placeholder Limbs")
    TObjectPtr<UStaticMeshComponent> LeftLeg;

    UPROPERTY(VisibleAnywhere, Category = "First Person|Placeholder Limbs")
    TObjectPtr<UStaticMeshComponent> RightLeg;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartJump();
    void StopJump();
    void StartSprint();
    void StopSprint();
};
