#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BRWorldBuilder.generated.h"

class UStaticMesh;

UCLASS()
class FREEFIRECLONE_API ABRWorldBuilder : public AActor
{
    GENERATED_BODY()

public:
    ABRWorldBuilder();
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    void AddBlock(const FVector& Location, const FVector& Scale);
};
