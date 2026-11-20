# Main Menu UI

This contribution adds the first reusable English main menu for Duke of Burgundy. It provides a simple visual foundation and exposes button actions through Blueprint event dispatchers, allowing gameplay and system logic to remain outside the UI widget.

## What was added

- Responsive English main menu widget: `/Game/UI/MainMenu/WBP_MainMenu`
- Renaissance castle background texture: `/Game/UI/Art/T_MainMenu_Background`
- Dark translucent menu panel for readable text
- English labels, tooltips, subtitle, and version text
- Normal, hovered, pressed, and disabled button states
- Five public Blueprint event dispatchers

The visible options are `NEW GAME`, `CONTINUE`, `SETTINGS`, `CREDITS`, and `QUIT`.

## Public click interfaces

| Button variable | Event dispatcher | Intended use |
| --- | --- | --- |
| `Btn_NewGame` | `OnNewGameRequested` | Load the opening story or gameplay map |
| `Btn_Continue` | `OnContinueRequested` | Query save data and load the saved state |
| `Btn_Settings` | `OnSettingsRequested` | Open a separate settings widget |
| `Btn_Credits` | `OnCreditsRequested` | Open a separate credits widget |
| `Btn_Quit` | `OnQuitRequested` | Show confirmation and exit through the owning controller |

Each button's `OnClicked` event is already connected to its matching dispatcher. Other systems should bind to these dispatchers instead of editing the internal button graph.

## Integration

1. Create `WBP_MainMenu` from the Player Controller, HUD, or a dedicated menu level.
2. Add the created widget to the viewport.
3. Set input mode to `UI Only` or `Game and UI`.
4. Enable the mouse cursor on the owning Player Controller.
5. Bind project-specific logic to the event dispatchers listed above.

Example Blueprint flow:

```text
Begin Play
  -> Create Widget (WBP_MainMenu)
  -> Bind Event to OnNewGameRequested
  -> Bind Event to OnContinueRequested
  -> Bind Event to OnSettingsRequested
  -> Bind Event to OnCreditsRequested
  -> Bind Event to OnQuitRequested
  -> Add to Viewport
  -> Set Input Mode UI Only
  -> Show Mouse Cursor
```

## Ownership boundaries

`WBP_MainMenu` owns presentation and user input only. It should not own map loading, save-game queries, settings persistence, credits data, or application shutdown. Those operations belong in the Player Controller, Game Instance, subsystem, or other owning gameplay class.

`CONTINUE` is currently enabled for interface testing. The owning system should disable it when no valid save exists.

## Files

- `Content/UI/MainMenu/WBP_MainMenu.uasset`
- `Content/UI/Art/T_MainMenu_Background.uasset`
- `Content/UI/Art_Source/MainMenu_Background.png`

## Visual direction

The background is a lightweight painterly Renaissance castle interior at dusk. Its composition leaves low-contrast space on the left for the menu and uses charcoal, muted navy, burgundy, and aged-gold colors. It contains no embedded text, logos, characters, or UI elements.

## Validation

- The widget compiles successfully in Unreal Engine 5.8.
- All five click events are connected to their matching dispatchers.
- The widget and texture assets are saved.
- All player-facing UI text is English.
