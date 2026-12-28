#include "BRGameMode.h"
#include "BRPlayerCharacter.h"
#include "BRBotCharacter.h"
#include "BRHUD.h"
#include "BRWorldBuilder.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ABRGameMode::ABRGameMode()
{
    DefaultPawnClass = ABRPlayerCharacter::StaticClass();
    HUDClass = ABRHUD::StaticClass();
    BotClass = ABRBotCharacter::StaticClass();
    OfflineBotCount = 1;
}

void ABRGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (!GetWorld()) return;

    GetWorld()->SpawnActor<ABRWorldBuilder>(ABRWorldBuilder::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);

    if (!BotClass) return;
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player) return;

    const int32 BotCount = FMath::Clamp(OfflineBotCount, 0, 49);
    for (int32 Index = 0; Index < BotCount; ++Index)
    {
        const float Angle = (2.0f * PI * static_cast<float>(Index) / FMath::Max(1, BotCount))
            + FMath::FRandRange(-0.12f, 0.12f);
        const float Radius = FMath::FRandRange(1300.0f, 1900.0f);
        const FVector Offset(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius, 0.0f);
        const FVector SpawnLocation = Player->GetActorLocation() + Offset;
        const FRotator SpawnRotation = (Player->GetActorLocation() - SpawnLocation).Rotation();

        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        GetWorld()->SpawnActor<APawn>(BotClass, SpawnLocation, SpawnRotation, SpawnParams);
    }
}
