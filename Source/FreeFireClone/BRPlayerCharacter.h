#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BRPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class FREEFIRECLONE_API ABRPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ABRPlayerCharacter();
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

    UFUNCTION(BlueprintCallable, Category="Combat")
    void FireWeapon();

    UFUNCTION(BlueprintCallable, Category="Combat")
    void ApplyDamage(float Amount);

    UFUNCTION(BlueprintPure, Category="Combat")
    float GetHealth() const { return Health; }

protected:
    virtual void BeginPlay() override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void HandleTouch(ETouchIndex FingerIndex, FVector Location);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
    float Health = 100.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float WeaponDamage = 25.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float WeaponRange = 12000.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float FireInterval = 0.18f;

    float LastFireTime = -1000.0f;
};