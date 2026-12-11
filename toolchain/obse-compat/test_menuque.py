"""Exercise the released LINK and AAV ESPs together in a disposable game."""
import argparse
import hashlib
from pathlib import Path
import shutil

from test_game import HERE, check_example, run_game, stage_game


def query_file(stage, name, body):
    # The menu may already have closed on failure. Report the observed state in either mode.
    source = f"scn MenuQueProbe\nfloat value\nstring_var label\nbegin gamemode\n{body}\nend\nbegin menumode\n{body}\nend\n"
    (stage / name).write_text(source, encoding="ascii")


def check_link(stage, ini):
    pane = r"CFG_background\CFG_page\CFG_page_window\CFG_page_window_pane"
    query_file(stage, "link-menu.txt", f'''set value to GetMenuFloatValue "init\\_menutype" 1011
PrintToConsole "LINK-MENU %.0f" value
set value to GetMenuFloatValue "{pane}\\1\\listindex" 1011
PrintToConsole "LINK-ROW-INDEX %.0f" value
let label := GetMenuStringValue "{pane}\\0\\user2" 1011
PrintToConsole "LINK-FIRST-ROW %z" label
set value to LINK.currentmodssorttype
PrintToConsole "LINK-SORT %.0f" value
ClickMenuButton "#121" 1011''')
    query_file(stage, "link-sort.txt", '''set value to LINK.currentmodssorttype
PrintToConsole "LINK-SORT-AFTER %.0f" value
ClickMenuButton "#121" 1011''')
    query_file(stage, "pick.txt", f'''set value to GetModIndex "LINK.esp"
ClickMenuButton "{pane}\\%.0f" value 1011''')
    choice = f'''let label := GetMenuStringValue "{pane}\\1\\user1" 1011
PrintToConsole "LINK-SETTING-TITLE %z" label
let label := GetMenuStringValue "{pane}\\1\\user3" 1011
PrintToConsole "LINK-CHOICE %z" label'''
    query_file(stage, "choice.txt", choice)
    query_file(stage, "cfg.txt", '''set value to GetMenuFloatValue "init\\_menutype" 1011
PrintToConsole "LINK-CONFIG %.0f" value
set value to LINK.totalsettings
PrintToConsole "LINK-SETTINGS %.0f" value
let label := GetMenuStringValue "CFG_background\\CFG_title\\string" 1011
PrintToConsole "LINK-CONFIG-TITLE %z" label''' + "\n" + choice + f'\nClickMenuButton "{pane}\\1" 1011')
    read_state = '''set value to IsPluginInstalled "AddActorValues"
PrintToConsole "AAV-PRESENT %.0f" value
set value to GetPluginVersion "OBSE_Kyoma_MenuQue"
PrintToConsole "MENUQUE-VERSION %.0f" value
set value to LINK.currentversion
PrintToConsole "LINK-VERSION %.0f" value
set value to LINK.ini_version
PrintToConsole "LINK-INI %.0f" value
set value to GetQuestRunning LINK
PrintToConsole "LINK-RUNNING %.0f" value
let skillRef := GetSkillForm 26
let label := GetTexturePath skillRef
PrintToConsole "SKILL-ICON %z" label
let skillRef := GetSkillForm 255
if skillRef == 0
    PrintToConsole "INVALID-SKILL-OK"
endif'''
    run_game(stage, ini, "link-menu", None, "DemoExpired", read_state,
             ["AAV-PRESENT 1", "MENUQUE-VERSION 16", "LINK-VERSION 140", "LINK-INI 140", "LINK-RUNNING 1",
              r"SKILL-ICON Menus\Class\Attributes\load_image_acrobatics.dds", "INVALID-SKILL-OK",
              "LINK-MENU 1001", "LINK-ROW-INDEX 1", "LINK-FIRST-ROW Oblivion.esm", "LINK-SORT 0", "LINK-SORT-AFTER 1",
              "LINK-CONFIG 1002", "LINK-SETTINGS 8", "LINK-CONFIG-TITLE LINK",
              "LINK-SETTING-TITLE Sort mods by", "LINK-CHOICE Index", "LINK-CHOICE Name"],
             declarations="string_var label\nref skillRef",
             later_commands=[(3, "OpenPauseMenu"), (5, 'ClickMenuButton "#7" 1013'),
                             (7, 'ClickMenuButton "#9" 1015'), (11, "RunScriptFile link-menu.txt"),
                             (16, "RunScriptFile link-sort.txt"),
                             (19, "RunScriptFile pick.txt"), (24, "RunScriptFile cfg.txt"),
                             (27, "RunScriptFile choice.txt")],
             quit_after=32)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("binary", type=Path)
    parser.add_argument("save", type=Path)
    parser.add_argument("stage", type=Path)
    parser.add_argument("--example", type=Path, required=True, help="released AddActorValues_example.esp")
    parser.add_argument("--link", type=Path, required=True, help="unpacked LINK 1.4 directory")
    args = parser.parse_args()
    stage = args.stage.resolve()
    ini = stage_game(args.game, args.binary.resolve(), args.save, stage)
    for name in ("add-actor-values", "menuque"):
        package = HERE.parents[1] / "sdk/luau/examples" / name
        shutil.copytree(package, stage / "native-mods" / name)
    names = ("LINK.esp", "LINK.bsa", "LINK.ini", "LINK.cfg")
    original_hashes = {name: hashlib.sha256((args.link / name).read_bytes()).digest() for name in names}
    for name in names:
        target = stage / "Data" / name
        # stage_game hardlinks BSAs. Replace the staged entry if LINK is already installed.
        target.unlink(missing_ok=True)
        shutil.copy2(args.link / name, target)
    with (stage / "Plugins.txt").open("a", encoding="ascii") as plugins:
        plugins.write("\nLINK.esp\n")
    check_example(stage, ini, None, args.example)
    check_link(stage, ini)
    for name in names:
        installed = hashlib.sha256((stage / "Data" / name).read_bytes()).digest()
        if installed != original_hashes[name]:
            raise AssertionError(f"{name} changed during the game regression")
    print("LINK and AddActorValues ran from their original files.", flush=True)


if __name__ == "__main__":
    main()
