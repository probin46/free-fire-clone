#include "BRWorldBuilder.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"

ABRWorldBuilder::ABRWorldBuilder()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) CubeMesh = Cube.Object;
}

void ABRWorldBuilder::AddBlock(const FVector& Location, const FVector& Scale)
{
    if (!CubeMesh) return;
    UStaticMeshComponent* Block = NewObject<UStaticMeshComponent>(this);
    Block->SetStaticMesh(CubeMesh);
    Block->SetupAttachment(RootComponent);
    Block->SetRelativeLocation(Location);
    Block->SetRelativeScale3D(Scale);
    Block->SetCollisionProfileName(TEXT("BlockAll"));
    Block->RegisterComponent();
}

void ABRWorldBuilder::BeginPlay()
{
    Super::BeginPlay();

    AddBlock(FVector(0, 0, -120), FVector(60, 60, 1));
    AddBlock(FVector(0, 6000, 180), FVector(60, 1, 3));
    AddBlock(FVector(0, -6000, 180), FVector(60, 1, 3));
    AddBlock(FVector(6000, 0, 180), FVector(1, 60, 3));
    AddBlock(FVector(-6000, 0, 180), FVector(1, 60, 3));

    const FVector CoverLocations[] = {
        FVector(900, 700, 90), FVector(-900, 700, 90),
        FVector(900, -700, 90), FVector(-900, -700, 90),
        FVector(2200, 1600, 120), FVector(-2200, 1600, 120),
        FVector(2200, -1600, 120), FVector(-2200, -1600, 120),
        FVector(0, 2600, 150), FVector(0, -2600, 150),
        FVector(3400, 0, 140), FVector(-3400, 0, 140)
    };
    for (int32 Index = 0; Index < UE_ARRAY_COUNT(CoverLocations); ++Index)
    {
        const FVector Size = (Index % 3 == 0) ? FVector(5, 1.2f, 1.8f) : FVector(1.5f, 5, 1.8f);
        AddBlock(CoverLocations[Index], Size);
    }

    ADirectionalLight* Sun = GetWorld()->SpawnActor<ADirectionalLight>(
        ADirectionalLight::StaticClass(), FVector::ZeroVector, FRotator(-48.0f, -32.0f, 0.0f));
    if (Sun) Sun->GetLightComponent()->SetIntensity(10.0f);

    ASkyLight* Sky = GetWorld()->SpawnActor<ASkyLight>(ASkyLight::StaticClass());
    if (Sky)
    {
        Sky->GetLightComponent()->SetIntensity(1.0f);
        Sky->GetLightComponent()->RecaptureSky();
    }
}
