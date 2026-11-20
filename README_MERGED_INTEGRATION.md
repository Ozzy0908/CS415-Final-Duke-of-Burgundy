# Merged Integration Branch

## Integrated startup flow

The `merged` branch now includes a runtime English main menu backed by `UDukeGameInstance`. It provides New Game, Continue, Settings, Credits, and quit confirmation. New Game creates the `DukeOfBurgundy_Save` slot and starts the visual novel; Continue becomes available when that save exists. See `README_MENU_INTEGRATION.md` for the interface and test details.

This branch combines the team's current feature branches for integration testing without replacing `main`. It is a staging branch for checking compatibility, connecting systems, and identifying incomplete work before a pull request is considered.

## Branch

`merged`

## Included feature branches

### Visual Novel

Source branch: `VisualNovel`

Included work:

- Visual novel game mode and reference interface
- Dialogue widget and dialogue data table
- Letter-by-letter dialogue display
- Continue and skip dialogue behavior
- Screen shake visual effect support
- Choice button and choice grid framework
- Character, choice, and visual effect enums
- Dialogue struct, fonts, music, sound effects, backgrounds, and character sprites
- Visual novel test level

Primary level:

`/Game/VisualNovelLevels/L_VisualNovel`

This is currently the editor startup map and game default map.

### Town Exploration

Source branch: `feature/town-map-exploration`

Included work:

- Town map navigation widget
- Town map level
- Town square level
- Shop level
- Training grounds level

Primary assets:

- `/Game/TownExploration/UI/WPB_Townmap`
- `/Game/TownExploration/Maps/L_Townmap`
- `/Game/TownExploration/Maps/L_Townsquare`
- `/Game/TownExploration/Maps/L_Shop`
- `/Game/TownExploration/Maps/L_TrainingGrounds`

### RPG Combat

Source branch: `michelle-rpg-combat`

Included work:

- One-versus-one turn-based battle framework
- Battle game mode and battle manager
- Player and enemy combatant Blueprint
- Battle phase enum
- Health HUD and battle messages
- Defend behavior and enemy behavior
- Battle test level

Primary level:

`/Game/Combat/Maps/Lvl_Battle`

### Main Menu UI

Source branch: `weijiel4`

Included work:

- Responsive English main menu
- Renaissance castle menu background
- English labels, tooltips, subtitle, and version text
- Normal, hovered, pressed, and disabled button states
- Public click event dispatchers

Primary widget:

`/Game/UI/MainMenu/WBP_MainMenu`

Public interfaces:

| Button | Event dispatcher | Expected owner action |
| --- | --- | --- |
| `NEW GAME` | `OnNewGameRequested` | Load the opening story or gameplay map |
| `CONTINUE` | `OnContinueRequested` | Query save data and restore the saved state |
| `SETTINGS` | `OnSettingsRequested` | Open a settings widget |
| `CREDITS` | `OnCreditsRequested` | Open a credits widget |
| `QUIT` | `OnQuitRequested` | Confirm and exit through the owning controller |

Each button already broadcasts its matching dispatcher. Integration code should bind to these events instead of modifying the internal button graph.

## Current startup behavior

The project currently starts in the visual novel level using:

- `GameDefaultMap=/Game/VisualNovelLevels/L_VisualNovel`
- `GlobalDefaultGameMode=/Game/BP/Game/BP_GameMode.BP_GameMode_C`

The main menu widget is included but is not yet the startup screen. This is intentional for the first integration pass because changing the startup flow requires a team decision about the opening map and navigation ownership.

## Suggested integration flow

```text
Main Menu
  -> New Game
  -> Visual Novel
  -> Town Map
  -> Town Location or Battle
  -> Return to Visual Novel or Town Map
```

Recommended next steps:

1. Add a dedicated menu level or create the menu from a shared Player Controller.
2. Bind `OnNewGameRequested` to the agreed opening level.
3. Define shared state for dialogue choices, battle results, and town progression.
4. Connect visual novel choices to town and battle level transitions.
5. Decide how battle results return to the story and modify dialogue flags.
6. Add save data before implementing the final `CONTINUE` behavior.

## How to test

1. Install Unreal Engine 5.8.
2. Clone the repository with Git LFS enabled.
3. Check out `merged`.
4. Open `MyProject.uproject`.
5. Allow Unreal Engine to discover and load all assets.
6. Test the default visual novel level.
7. Open the town and battle maps directly from the Content Browser for isolated testing.
8. Open `/Game/UI/MainMenu/WBP_MainMenu` to test the menu layout and click dispatchers.

Useful commands:

```bash
git lfs install
git lfs pull
git checkout merged
```

## Validation performed

The merged branch was checked with Unreal Engine 5.8.2 using the `CompileAllBlueprints` commandlet.

Result:

- 0 Blueprint compile errors
- 0 Blueprint compile warnings
- 0 Blueprints failed to load
- Git LFS integrity check passed
- No Git merge conflicts occurred

## Known integration gaps

- The main menu is not yet the project startup screen.
- Menu dispatchers are available, but project-specific navigation is not connected.
- Visual novel, town exploration, and combat work as separate feature areas and still require shared progression state.
- `CONTINUE`, `SETTINGS`, `CREDITS`, and final quit confirmation require owning systems or additional widgets.
- A complete end-to-end playthrough has not yet been established.
- Gamepad and keyboard navigation for the main menu still need a dedicated test pass.

## Merge policy

This branch must remain separate from `main` until the team verifies the combined project in the Unreal Editor and agrees on the startup flow. Future feature work should continue on individual branches and be merged into this integration branch for testing before promotion to `main`.
