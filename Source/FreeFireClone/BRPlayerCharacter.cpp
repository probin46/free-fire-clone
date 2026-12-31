#include "BRPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ABRPlayerCharacter::ABRPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 330.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->SocketOffset = FVector(0.0f, 55.0f, 65.0f);

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 520.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = 520.0f;
    GetCharacterMovement()->JumpZVelocity = 620.0f;
    GetCharacterMovement()->AirControl = 0.35f;
}

void ABRPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
    DefaultWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;
}

void ABRPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &ABRPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &ABRPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &ABRPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &ABRPlayerCharacter::LookUp);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &ABRPlayerCharacter::FireWeapon);
    PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &ABRPlayerCharacter::ReloadWeapon);
    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &ABRPlayerCharacter::StartSprint);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &ABRPlayerCharacter::StopSprint);
    PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &ABRPlayerCharacter::ToggleCrouch);
    PlayerInputComponent->BindTouch(IE_Pressed, this, &ABRPlayerCharacter::HandleTouch);
    PlayerInputComponent->BindTouch(IE_Repeat, this, &ABRPlayerCharacter::HandleTouchMoved);
    PlayerInputComponent->BindTouch(IE_Released, this, &ABRPlayerCharacter::HandleTouchReleased);
}

void ABRPlayerCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
        AddMovementInput(FRotationMatrix(FRotator(0, Controller->GetControlRotation().Yaw, 0)).GetUnitAxis(EAxis::X), Value);
}

void ABRPlayerCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
        AddMovementInput(FRotationMatrix(FRotator(0, Controller->GetControlRotation().Yaw, 0)).GetUnitAxis(EAxis::Y), Value);
}

void ABRPlayerCharacter::HandleTouch(ETouchIndex FingerIndex, FVector Location)
{
    if (!GEngine || !GEngine->GameViewport) return;
    FVector2D ViewportSize;
    GEngine->GameViewport->GetViewportSize(ViewportSize);
    const FVector2D TouchPosition(Location.X, Location.Y);

    // Bottom-right action area fires; the remaining right side is swipe-to-aim.
    if (Location.X >= ViewportSize.X * 0.72f && Location.Y >= ViewportSize.Y * 0.68f)
    {
        FireWeapon();
        return;
    }

    if (Location.X >= ViewportSize.X * 0.52f)
    {
        bTouchLookActive = true;
        TouchLookFinger = FingerIndex;
        LastTouchLookPosition = TouchPosition;
    }
}

void ABRPlayerCharacter::HandleTouchMoved(ETouchIndex FingerIndex, FVector Location)
{
    if (!bTouchLookActive || FingerIndex != TouchLookFinger) return;
    const FVector2D CurrentPosition(Location.X, Location.Y);
    const FVector2D Delta = CurrentPosition - LastTouchLookPosition;
    LastTouchLookPosition = CurrentPosition;
    AddControllerYawInput(Delta.X * 0.12f);
    AddControllerPitchInput(-Delta.Y * 0.10f);
}

void ABRPlayerCharacter::HandleTouchReleased(ETouchIndex FingerIndex, FVector Location)
{
    if (bTouchLookActive && FingerIndex == TouchLookFinger)
        bTouchLookActive = false;
}

void ABRPlayerCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void ABRPlayerCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }

void ABRPlayerCharacter::StartSprint()
{
    if (!bIsDead && !bIsCrouched) GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ABRPlayerCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
}

void ABRPlayerCharacter::ToggleCrouch()
{
    if (bIsCrouched) UnCrouch();
    else Crouch();
    GetCharacterMovement()->MaxWalkSpeed = bIsCrouched ? DefaultWalkSpeed * 0.55f : DefaultWalkSpeed;
}

void ABRPlayerCharacter::FireWeapon()
{
    if (!GetWorld() || bIsDead || bIsReloading || AmmoInMagazine <= 0 ||
        GetWorld()->GetTimeSeconds() - LastFireTime < FireInterval) return;

    LastFireTime = GetWorld()->GetTimeSeconds();
    --AmmoInMagazine;

    FVector ViewLocation;
    FRotator ViewRotation;
    if (Controller) Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
    else { ViewLocation = GetActorLocation(); ViewRotation = GetActorRotation(); }

    const FVector End = ViewLocation + ViewRotation.Vector() * WeaponRange;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(WeaponTrace), true, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, End, ECC_Visibility, Params))
    {
        if (AActor* HitActor = Hit.GetActor())
            UGameplayStatics::ApplyDamage(HitActor, WeaponDamage, Controller, this, UDamageType::StaticClass());
    }

    if (AmmoInMagazine <= 0 && ReserveAmmo > 0) ReloadWeapon();
}

void ABRPlayerCharacter::ReloadWeapon()
{
    if (!GetWorld() || bIsDead || bIsReloading || AmmoInMagazine >= MagazineCapacity || ReserveAmmo <= 0) return;
    bIsReloading = true;
    GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &ABRPlayerCharacter::FinishReload, ReloadDuration, false);
}

void ABRPlayerCharacter::FinishReload()
{
    if (bIsDead) return;
    const int32 Needed = MagazineCapacity - AmmoInMagazine;
    const int32 Loaded = FMath::Min(Needed, ReserveAmmo);
    AmmoInMagazine += Loaded;
    ReserveAmmo -= Loaded;
    bIsReloading = false;
}

float ABRPlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (bIsDead || DamageAmount <= 0.0f) return 0.0f;
    const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    ApplyDamage(Applied > 0.0f ? Applied : DamageAmount);
    return Applied;
}

void ABRPlayerCharacter::ApplyDamage(float Amount)
{
    if (bIsDead || Amount <= 0.0f) return;
    Health = FMath::Clamp(Health - Amount, 0.0f, MaxHealth);
    if (Health <= 0.0f)
    {
        bIsDead = true;
        GetCharacterMovement()->DisableMovement();
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        DisableInput(Cast<APlayerController>(Controller));
    }
}
