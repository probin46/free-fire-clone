#include "BRBotCharacter.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"

ABRBotCharacter::ABRBotCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
}

void ABRBotCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = 390.0f;
    WeaponDamage = BotDamage;
    FireInterval = AttackRate;
}

void ABRBotCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    AAIController* AI = Cast<AAIController>(GetController());
    if (GetHealth() <= 0.0f)
    {
        if (!bDeathHandled)
        {
            bDeathHandled = true;
            if (AI) AI->StopMovement();
            GetCharacterMovement()->DisableMovement();
            SetActorEnableCollision(false);
            SetLifeSpan(5.0f);
        }
        return;
    }

    if (!GetWorld() || !AI) return;
    const float Now = GetWorld()->GetTimeSeconds();

    if (Now >= NextTargetScanTime || !CurrentTarget.IsValid() || CurrentTarget->GetHealth() <= 0.0f)
    {
        NextTargetScanTime = Now + TargetScanInterval;
        TArray<AActor*> Candidates;
        UGameplayStatics::GetAllActorsOfClass(this, ABRPlayerCharacter::StaticClass(), Candidates);

        ABRPlayerCharacter* BestTarget = nullptr;
        float BestDistanceSquared = FMath::Square(DetectionRange);
        for (AActor* Candidate : Candidates)
        {
            ABRPlayerCharacter* Character = Cast<ABRPlayerCharacter>(Candidate);
            if (!Character || Character == this || Character->GetHealth() <= 0.0f) continue;

            const float DistanceSquared = FVector::DistSquared(GetActorLocation(), Character->GetActorLocation());
            if (DistanceSquared < BestDistanceSquared)
            {
                BestDistanceSquared = DistanceSquared;
                BestTarget = Character;
            }
        }
        CurrentTarget = BestTarget;
    }

    ABRPlayerCharacter* Target = CurrentTarget.Get();
    if (!Target) return;

    const FVector ToTarget = Target->GetActorLocation() - GetActorLocation();
    const float Distance = ToTarget.Size();
    const FRotator AimRotation = ToTarget.Rotation();
    AI->SetControlRotation(FMath::RInterpTo(AI->GetControlRotation(), AimRotation, DeltaSeconds, 7.0f));

    const bool bHasLineOfSight = AI->LineOfSightTo(Target);
    if (Distance > AttackRange || !bHasLineOfSight)
    {
        AddMovementInput(ToTarget.GetSafeNormal(), 1.0f);
        return;
    }

    AI->StopMovement();
    if (IsReloading()) return;
    if (GetAmmoInMagazine() <= 0)
    {
        ReloadWeapon();
        return;
    }

    if (Now >= NextAttackTime)
    {
        NextAttackTime = Now + AttackRate;
        FireWeapon();
    }
}
