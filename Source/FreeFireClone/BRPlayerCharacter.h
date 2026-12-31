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
    void ReloadWeapon();

    UFUNCTION(BlueprintPure, Category="Combat")
    int32 GetAmmoInMagazine() const { return AmmoInMagazine; }

    UFUNCTION(BlueprintPure, Category="Combat")
    int32 GetReserveAmmo() const { return ReserveAmmo; }

    UFUNCTION(BlueprintPure, Category="Combat")
    bool IsReloading() const { return bIsReloading; }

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
    void HandleTouchMoved(ETouchIndex FingerIndex, FVector Location);
    void HandleTouchReleased(ETouchIndex FingerIndex, FVector Location);
    void StartSprint();
    void StopSprint();
    void ToggleCrouch();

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

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
    int32 MagazineCapacity = 30;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
    int32 AmmoInMagazine = 30;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
    int32 ReserveAmmo = 120;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float ReloadDuration = 1.8f;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float SprintSpeed = 760.0f;

    float DefaultWalkSpeed = 520.0f;
    bool bIsReloading = false;
    bool bIsDead = false;
    bool bTouchLookActive = false;
    ETouchIndex TouchLookFinger = ETouchIndex::Touch1;
    FVector2D LastTouchLookPosition = FVector2D::ZeroVector;
    FTimerHandle ReloadTimerHandle;

    void FinishReload();
};
