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

    UPROPERTY(EditDefaultsOnly, Category="Match")
    TSubclassOf<APawn> BotClass;

    UPROPERTY(EditAnywhere, Category="Match", meta=(ClampMin="0", ClampMax="49"))
    int32 OfflineBotCount = 1;
};
