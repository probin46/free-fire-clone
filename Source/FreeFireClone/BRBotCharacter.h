#pragma once

#include "CoreMinimal.h"
#include "BRPlayerCharacter.h"
#include "BRBotCharacter.generated.h"

UCLASS()
class FREEFIRECLONE_API ABRBotCharacter : public ABRPlayerCharacter
{
    GENERATED_BODY()

public:
    ABRBotCharacter();
    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category="AI")
    float DetectionRange = 5000.0f;

    UPROPERTY(EditAnywhere, Category="AI")
    float AttackRange = 1800.0f;

    UPROPERTY(EditAnywhere, Category="AI")
    float BotDamage = 8.0f;

    UPROPERTY(EditAnywhere, Category="AI")
    float AttackRate = 1.1f;

    UPROPERTY(EditAnywhere, Category="AI")
    float TargetScanInterval = 0.5f;

private:
    float NextAttackTime = 0.0f;
    float NextTargetScanTime = 0.0f;
    bool bDeathHandled = false;
    TWeakObjectPtr<ABRPlayerCharacter> CurrentTarget;
};
