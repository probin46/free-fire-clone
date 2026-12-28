#include "BRPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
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
    PlayerInputComponent->BindTouch(IE_Pressed, this, &ABRPlayerCharacter::HandleTouch);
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

void ABRPlayerCharacter::HandleTouch(ETouchIndex FingerIndex, FVector Location) { FireWeapon(); }

void ABRPlayerCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void ABRPlayerCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }

void ABRPlayerCharacter::FireWeapon()
{
    if (!GetWorld() || bIsReloading || AmmoInMagazine <= 0 || GetWorld()->GetTimeSeconds() - LastFireTime < FireInterval) return;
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
        {
            UGameplayStatics::ApplyDamage(HitActor, WeaponDamage, Controller, this, UDamageType::StaticClass());
        }
    }
}

void ABRPlayerCharacter::ReloadWeapon()
{
    if (!GetWorld() || bIsReloading || AmmoInMagazine >= MagazineCapacity || ReserveAmmo <= 0) return;
    bIsReloading = true;
    GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &ABRPlayerCharacter::FinishReload, ReloadDuration, false);
}

void ABRPlayerCharacter::FinishReload()
{
    const int32 Needed = MagazineCapacity - AmmoInMagazine;
    const int32 Loaded = FMath::Min(Needed, ReserveAmmo);
    AmmoInMagazine += Loaded;
    ReserveAmmo -= Loaded;
    bIsReloading = false;
}

float ABRPlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    ApplyDamage(Applied > 0.0f ? Applied : DamageAmount);
    return DamageAmount;
}

void ABRPlayerCharacter::ApplyDamage(float Amount)
{
    Health = FMath::Clamp(Health - Amount, 0.0f, MaxHealth);
    if (Health <= 0.0f) DisableInput(Cast<APlayerController>(Controller));
}