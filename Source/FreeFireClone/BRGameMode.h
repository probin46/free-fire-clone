#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BRGameMode.generated.h"

UCLASS()
class FREEFIRECLONE_API ABRGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ABRGameMode();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditDefaultsOnly, Category="Match")
    TSubclassOf<APawn> BotClass;

    UPROPERTY(EditAnywhere, Category="Match", meta=(ClampMin="0", ClampMax="49"))
    int32 OfflineBotCount = 49;

    UFUNCTION(BlueprintPure, Category="Match")
    float GetSafeZoneRadius() const { return SafeZoneRadius; }

    UFUNCTION(BlueprintPure, Category="Match")
    int32 GetAliveCount() const { return AliveCount; }

    UFUNCTION(BlueprintPure, Category="Match")
    int32 GetInitialFighterCount() const { return InitialFighterCount; }

    UFUNCTION(BlueprintPure, Category="Match")
    bool IsMatchOver() const { return bMatchOver; }

private:
    void UpdateMatch(float DeltaSeconds);
    float MatchElapsed = 0.0f;
    float SafeZoneRadius = 5200.0f;
    float SafeZoneStartRadius = 5200.0f;
    float SafeZoneEndRadius = 450.0f;
    float SafeZoneShrinkDuration = 600.0f;
    float ZoneDamageInterval = 1.0f;
    float ZoneDamageAccumulator = 0.0f;
    int32 AliveCount = 0;
    int32 InitialFighterCount = 0;
    bool bMatchOver = false;
};
