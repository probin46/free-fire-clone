#include "BRHUD.h"
#include "BRPlayerCharacter.h"
#include "BRGameMode.h"
#include "Engine/Canvas.h"
#include "CanvasItem.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

void ABRHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !PlayerOwner) return;
    ABRPlayerCharacter* Player = Cast<ABRPlayerCharacter>(PlayerOwner->GetPawn());
    if (!Player) return;

    const float W = Canvas->SizeX;
    const float H = Canvas->SizeY;
    const float Scale = FMath::Clamp(W / 1280.0f, 0.75f, 1.8f);
    auto DrawLabel = [this, Scale](const FString& Text, float X, float Y, FLinearColor Color)
    {
        FCanvasTextItem Item(FVector2D(X, Y), FText::FromString(Text), GEngine->GetMediumFont(), Color);
        Item.Scale = FVector2D(Scale, Scale);
        Item.EnableShadow(FLinearColor::Black);
        Canvas->DrawItem(Item);
    };

    const float Health = Player->GetHealth();
    DrawLabel(TEXT("WILD FIRE"), 28.0f, 24.0f, FLinearColor(1.0f, 0.34f, 0.04f));
    DrawLabel(FString::Printf(TEXT("HEALTH  %.0f"), Health), 28.0f, 62.0f,
        Health > 30.0f ? FLinearColor::White : FLinearColor(1.0f, 0.2f, 0.12f));
    DrawLabel(FString::Printf(TEXT("AMMO  %d / %d"), Player->GetAmmoInMagazine(), Player->GetReserveAmmo()),
        W - 260.0f * Scale, H - 76.0f * Scale, FLinearColor::White);

    if (ABRGameMode* Mode = GetWorld() ? GetWorld()->GetAuthGameMode<ABRGameMode>() : nullptr)
    {
        DrawLabel(FString::Printf(TEXT("ALIVE  %d / %d"), Mode->GetAliveCount(), Mode->GetInitialFighterCount()), W - 240.0f * Scale, 28.0f, FLinearColor::White);
        DrawLabel(FString::Printf(TEXT("SAFE ZONE  %.0f m"), Mode->GetSafeZoneRadius() / 100.0f),
            28.0f, 100.0f, FLinearColor(0.3f, 0.85f, 1.0f));
        if (Mode->IsMatchOver())
            DrawLabel(TEXT("MATCH COMPLETE"), W * 0.5f - 110.0f * Scale, H * 0.22f, FLinearColor(1.0f, 0.55f, 0.12f));
    }

    DrawLabel(TEXT("WASD MOVE   MOUSE AIM   LMB FIRE   R RELOAD   SHIFT SPRINT   CTRL CROUCH   SPACE JUMP"),
        28.0f, H - 42.0f * Scale, FLinearColor(0.72f, 0.76f, 0.8f));
    const float CX = W * 0.5f;
    const float CY = H * 0.5f;
    Canvas->DrawLine(CX - 9.0f * Scale, CY, CX - 3.0f * Scale, CY, FLinearColor::White, 1.5f);
    Canvas->DrawLine(CX + 3.0f * Scale, CY, CX + 9.0f * Scale, CY, FLinearColor::White, 1.5f);
    Canvas->DrawLine(CX, CY - 9.0f * Scale, CX, CY - 3.0f * Scale, FLinearColor::White, 1.5f);
    Canvas->DrawLine(CX, CY + 3.0f * Scale, CX, CY + 9.0f * Scale, FLinearColor::White, 1.5f);
}
