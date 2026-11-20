import unreal


MAP_PATH = "/Game/UI/MainMenu/L_MainMenu"


def main():
    level_editor = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    if unreal.EditorAssetLibrary.does_asset_exist(MAP_PATH):
        if not level_editor.load_level(MAP_PATH):
            raise RuntimeError(f"Failed to load main menu map: {MAP_PATH}")
    elif not level_editor.new_level(MAP_PATH):
        raise RuntimeError(f"Failed to create main menu map: {MAP_PATH}")

    menu_game_mode = unreal.load_class(None, "/Script/MyProject.DukeMainMenuGameMode")
    if not menu_game_mode:
        raise RuntimeError("Failed to load DukeMainMenuGameMode")

    world = unreal.EditorLevelLibrary.get_editor_world()
    world.get_world_settings().set_editor_property("default_game_mode", menu_game_mode)

    if not level_editor.save_current_level():
        raise RuntimeError(f"Failed to save main menu map: {MAP_PATH}")

    unreal.log(f"Configured main menu map: {MAP_PATH}")


main()
