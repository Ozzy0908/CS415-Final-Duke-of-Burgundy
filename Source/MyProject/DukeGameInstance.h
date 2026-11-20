#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "DukeGameInstance.generated.h"

class SWidget;

UCLASS()
class MYPROJECT_API UDukeGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    virtual void StartGameInstance() override;
    virtual void OnStart() override;
    virtual void Shutdown() override;

    void StartNewGame();
    void ContinueGame();
    void RequestQuit();
    bool HasSaveGame() const;
    void HideMainMenu();

    static const FString SaveSlot;

private:
    void ShowMainMenu();
    void RunSmokeTest();
    TSharedPtr<SWidget> MenuWidget;
};
