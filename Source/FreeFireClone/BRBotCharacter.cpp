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
}

void ABRBotCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (GetHealth() <= 0.0f) return;

    APawn* Target = UGameplayStatics::GetPlayerPawn(this, 0);
    AAIController* AI = Cast<AAIController>(GetController());
    if (!Target || !AI) return;

    const float Distance = FVector::Dist(GetActorLocation(), Target->GetActorLocation());
    if (Distance > DetectionRange) return;

    AI->MoveToActor(Target, AttackRange * 0.75f);
    const FVector Aim = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    SetActorRotation(FMath::RInterpTo(GetActorRotation(), Aim.Rotation(), DeltaSeconds, 4.0f));

    if (Distance <= AttackRange && GetWorld()->GetTimeSeconds() >= NextAttackTime)
    {
        NextAttackTime = GetWorld()->GetTimeSeconds() + AttackRate;
        UGameplayStatics::ApplyDamage(Target, BotDamage, AI, this, UDamageType::StaticClass());
    }
}