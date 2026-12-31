#include "BRGameMode.h"
#include "BRPlayerCharacter.h"
#include "BRBotCharacter.h"
#include "BRHUD.h"
#include "BRWorldBuilder.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ABRGameMode::ABRGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ABRPlayerCharacter::StaticClass();
    HUDClass = ABRHUD::StaticClass();
    BotClass = ABRBotCharacter::StaticClass();
    OfflineBotCount = 49;
}

void ABRGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (!GetWorld()) return;

    GetWorld()->SpawnActor<ABRWorldBuilder>(ABRWorldBuilder::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    InitialFighterCount = Player ? 1 : 0;
    if (BotClass && Player)
    {
        const int32 BotCount = FMath::Clamp(OfflineBotCount, 0, 49);
        for (int32 Index = 0; Index < BotCount; ++Index)
        {
            const float Angle = (2.0f * PI * static_cast<float>(Index) / FMath::Max(1, BotCount))
                + FMath::FRandRange(-0.12f, 0.12f);
            const float Radius = FMath::FRandRange(1300.0f, 4300.0f);
            const FVector Offset(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius, 0.0f);
            const FVector SpawnLocation = Player->GetActorLocation() + Offset;
            const FRotator SpawnRotation = (Player->GetActorLocation() - SpawnLocation).Rotation();
            FActorSpawnParameters SpawnParams;
            SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
            if (GetWorld()->SpawnActor<APawn>(BotClass, SpawnLocation, SpawnRotation, SpawnParams))
                ++InitialFighterCount;
        }
    }
    UpdateMatch(0.0f);
}

void ABRGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateMatch(DeltaSeconds);
}

void ABRGameMode::UpdateMatch(float DeltaSeconds)
{
    if (bMatchOver || !GetWorld()) return;
    MatchElapsed += DeltaSeconds;
    const float Alpha = FMath::Clamp(MatchElapsed / SafeZoneShrinkDuration, 0.0f, 1.0f);
    SafeZoneRadius = FMath::Lerp(SafeZoneStartRadius, SafeZoneEndRadius, Alpha);

    ZoneDamageAccumulator += DeltaSeconds;
    if (ZoneDamageAccumulator >= ZoneDamageInterval)
    {
        const float DamageStep = ZoneDamageAccumulator;
        ZoneDamageAccumulator = 0.0f;
        TArray<AActor*> Fighters;
        UGameplayStatics::GetAllActorsOfClass(this, ABRPlayerCharacter::StaticClass(), Fighters);
        AliveCount = 0;
        for (AActor* Actor : Fighters)
        {
            ABRPlayerCharacter* Fighter = Cast<ABRPlayerCharacter>(Actor);
            if (!Fighter || Fighter->GetHealth() <= 0.0f) continue;
            ++AliveCount;
            const FVector FlatLocation(Fighter->GetActorLocation().X, Fighter->GetActorLocation().Y, 0.0f);
            if (FlatLocation.Size2D() > SafeZoneRadius)
                UGameplayStatics::ApplyDamage(Fighter, 5.0f * DamageStep, nullptr, this, UDamageType::StaticClass());
        }
        // Do not declare a winner if every fighter failed to spawn or everyone was eliminated.
        // The match is complete only when exactly one fighter remains from a real multi-fighter match.
        if (InitialFighterCount > 1 && AliveCount == 1) bMatchOver = true;
    }
}
