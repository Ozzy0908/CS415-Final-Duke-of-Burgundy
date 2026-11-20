# Main Menu, Save, Continue, and Quit Integration

This branch adds a self-contained runtime menu flow to the merged project. All player-facing text is English.

## Included

- Full-screen startup menu: **NEW GAME**, **CONTINUE**, **SETTINGS**, **CREDITS**, and **QUIT**.
- Dedicated startup map: `/Game/UI/MainMenu/L_MainMenu`; gameplay is not initialized behind the menu.
- Dedicated `ADukeMainMenuGameMode` prevents gameplay pawns and HUDs from spawning in the menu map.
- **NEW GAME** creates save slot `DukeOfBurgundy_Save` and opens `/Game/VisualNovelLevels/L_VisualNovel`.
- **CONTINUE** is disabled until a valid save exists, then opens the saved map.
- **QUIT** displays a confirmation page before closing the game.
- Settings and Credits have working pages and Back navigation.
- Mouse cursor, UI-only input, and paused gameplay are applied while the menu is open.
- Existing `/Game/UI/MainMenu/WBP_MainMenu` and its Blueprint event dispatchers remain available to designers.

## Runtime interface

The implementation is owned by `UDukeGameInstance` (`/Script/MyProject.DukeGameInstance`) and is selected in `Config/DefaultEngine.ini`.

Public C++ methods available for later Blueprint/C++ integration:

- `StartNewGame()`
- `ContinueGame()`
- `RequestQuit()`
- `HasSaveGame()`
- `HideMainMenu()`

The save data class is `UDukeSaveGame`. Add future progress fields there and update the save before changing maps or reaching checkpoints.

## Run

1. Open `MyProject.uproject` with Unreal Engine 5.8.
2. If prompted, allow Unreal to build the `MyProject` module.
3. Press **Play**. The menu appears over the configured startup level.
4. Select **NEW GAME** to create the initial save and begin the visual novel.
5. Restart Play and select **CONTINUE** to load the saved map.

For a standalone run, package or launch the project normally. The save file is managed by Unreal under the project's Saved/SaveGames directory and should not be committed.

## Automated smoke test

Pass `-DukeMenuSmokeTest` to an unattended game launch. It creates, reads, validates, and deletes a temporary automation save, prints `DUKE_MENU_SMOKE_TEST: PASS`, and exits with code 0. It never deletes the player's `DukeOfBurgundy_Save` slot.
