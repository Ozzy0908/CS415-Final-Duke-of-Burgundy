#include "DukeMainMenuGameMode.h"

ADukeMainMenuGameMode::ADukeMainMenuGameMode()
{
    DefaultPawnClass = nullptr;
    HUDClass = nullptr;
    SpectatorClass = nullptr;
}

void ADukeMainMenuGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
    // The main menu only needs a local player controller for UI input.
    // It intentionally does not spawn a pawn or spectator.
}
