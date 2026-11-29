#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ZDPlayerCharacter.generated.h"

class UCameraComponent;

/** Camera-only first-person character for the single-player demo. */
UCLASS()
class ZDCHARACTER_API AZDPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AZDPlayerCharacter();

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(VisibleAnywhere, Category = "First Person")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartJump();
    void StopJump();
};
