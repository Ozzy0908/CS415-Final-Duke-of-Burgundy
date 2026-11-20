#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DukeMainMenuGameMode.generated.h"

UCLASS()
class MYPROJECT_API ADukeMainMenuGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ADukeMainMenuGameMode();

protected:
    virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;
};
