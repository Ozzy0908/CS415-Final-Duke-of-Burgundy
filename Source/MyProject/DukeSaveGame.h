#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "DukeSaveGame.generated.h"

UCLASS()
class MYPROJECT_API UDukeSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, Category="Save")
    FString MapPackageName = TEXT("/Game/VisualNovelLevels/L_VisualNovel");

    UPROPERTY(VisibleAnywhere, Category="Save")
    FDateTime SavedAt = FDateTime::Now();
};
