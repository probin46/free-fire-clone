#include "BRGameMode.h"
#include "BRPlayerCharacter.h"
#include "BRBotCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ABRGameMode::ABRGameMode()
{
    DefaultPawnClass = ABRPlayerCharacter::StaticClass();
    BotClass = ABRBotCharacter::StaticClass();
}

void ABRGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (!GetWorld()) return;

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player) return;

    for (int32 Index = 0; Index < FMath::Clamp(OfflineBotCount, 0, 49); ++Index)
    {
        const FVector SpawnLocation = Player->GetActorLocation() + FVector(900.0f + Index * 180.0f, 350.0f, 120.0f);
        GetWorld()->SpawnActor<APawn>(BotClass, SpawnLocation, FRotator::ZeroRotator);
    }
}