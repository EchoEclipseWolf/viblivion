"""Run the released Horse Gameplay Overhaul and LINK ESPs in a disposable game."""
import argparse
import hashlib
import shutil
from pathlib import Path

from test_game import HERE, run_game, stage_game
from test_menuque import query_file
from test_horse_menus import check_horse_menus
from test_horse_controller import check_horse_controller

HORSE = "Horse Gameplay Overhaul.esp"
PANE = r"CFG_background\CFG_page\CFG_page_window\CFG_page_window_pane"


def install(data, source, paths):
    hashes = {}
    for relative in paths:
        target = data / relative
        hashes[target] = hashlib.sha256((source / relative).read_bytes()).digest()
        target.parent.mkdir(exist_ok=True, parents=True)
        target.unlink(missing_ok=True)  # The staged game can have hardlinked BSAs.
        shutil.copy2(source / relative, target)
    return hashes


def check_configuration(stage, ini):
    query_file(stage, "pick.txt", f'''set value to GetModIndex "{HORSE}"
ClickMenuButton "{PANE}\\%.0f" value 1011''')
    query_file(stage, "settings.txt", f'''set value to LINK.totalsettings
PrintToConsole "HGO-ROWS %.0f" value
let label := GetMenuStringValue "CFG_background\\CFG_title\\string" 1011
PrintToConsole "HGO-PAGE %z" label
let label := GetMenuStringValue "{PANE}\\5\\user1" 1011
PrintToConsole "HGO-OPTION %z" label
ClickMenuButton "{PANE}\\5" 1011''')
    query_file(stage, "apply.txt", f'''let label := GetMenuStringValue "{PANE}\\5\\user3" 1011
PrintToConsole "HGO-CHOICE %z" label
ClickMenuButton "#100" 1011''')
    query_file(stage, "read.txt", '''set value to hgo.bTeleportHorse
PrintToConsole "HGO-APPLIED %.0f" value''')
    run_game(stage, ini, "horse-link", None, "GuestInput",
             'set value to hgo.bTeleportHorse\nPrintToConsole "HGO-DEFAULT %.0f" value',
             ["HGO-DEFAULT 1", "HGO-ROWS 11", "HGO-PAGE Horse Gameplay Overhaul",
              "HGO-OPTION Teleport Horse", "HGO-CHOICE No", "HGO-APPLIED 0"],
             later_commands=[(3, "OpenPauseMenu"), (5, 'ClickMenuButton "#7" 1013'),
                             (7, 'ClickMenuButton "#9" 1015'), (11, "RunScriptFile pick.txt"),
                             (15, "RunScriptFile settings.txt"), (18, "RunScriptFile apply.txt"),
                             (22, "RunScriptFile read.txt")], quit_after=25)


def check_book_and_trainer(stage, ini):
    query_file(stage, "book.txt", '''set value to MenuMode 1026
PrintToConsole "HGO-BOOK-OPEN %.0f" value
set value to Player.GetAVCurrentC hgo.avSkillCode
PrintToConsole "HGO-READ-LEVEL %.0f" value''')
    run_game(stage, ini, "horse-book", None, "GuestInput",
             '''set book to GetFormFromMod "Oblivion.esm" "024544"
set placed to Player.PlaceAtMe book 1 64 0
placed.Activate Player''',
             ["HGO-BOOK-OPEN 1", "HGO-READ-LEVEL 6"], declarations="ref book\nref placed",
             later_commands=[(5, "RunScriptFile book.txt")], quit_after=8)

    # A trainer freshly placed in the loaded cell can enter dialogue immediately.
    # A MoveTo on a distant persistent actor can leave its AI in low process.
    (stage / "talk.txt").write_text('''scn TalkToTrainer
ref npc
begin gamemode
let npc := GetModLocalData "trainerReference"
npc.Activate Player
end''', encoding="ascii")
    query_file(stage, "service.txt", '''set value to MenuMode 1009
PrintToConsole "HGO-DIALOG %.0f" value
ClickMenuButton "#9" 1009''')
    query_file(stage, "pay.txt", '''set value to MenuMode 1028
PrintToConsole "HGO-TRAINING-MENU %.0f" value
ClickMenuButton "#6" 1028''')
    trained = '''set value to Player.GetAVCurrentC hgo.avSkillCode
PrintToConsole "HGO-TRAINED-LEVEL %.0f" value
set gold to GetFormFromMod "Oblivion.esm" "00000F"
set value to Player.GetItemCount gold
let value := (GetModLocalData "trainerGoldBefore") - value
PrintToConsole "HGO-TRAINING-COST %.0f" value
if value > 0
    PrintToConsole "HGO-GOLD-PAID"
endif'''
    (stage / "trained.txt").write_text(
        f"scn VerifyTraining\nref gold\nfloat value\nbegin gamemode\n{trained}\nend\nbegin menumode\n{trained}\nend\n",
        encoding="ascii")
    run_game(stage, ini, "horse-training", None, "GuestInput",
             '''set baseNpc to GetFormFromMod "Oblivion.esm" "0545D9"
set npc to Player.PlaceAtMe baseNpc 1 72 0
SetModLocalData "trainerReference" npc
set gold to GetFormFromMod "Oblivion.esm" "00000F"
Player.AddItem gold 1000
set value to Player.GetItemCount gold
SetModLocalData "trainerGoldBefore" value
set value to Player.GetAVCurrentC hgo.avSkillCode
PrintToConsole "HGO-BEFORE-TRAINING %.0f" value''',
             ["HGO-BEFORE-TRAINING 5", "HGO-DIALOG 1", "HGO-TRAINING-MENU 1", "HGO-TRAINED-LEVEL 6", "HGO-GOLD-PAID"],
             declarations="ref baseNpc\nref npc\nref gold", later_commands=[(8, "RunScriptFile talk.txt"),
                 (18, "RunScriptFile service.txt"), (24, "RunScriptFile pay.txt"),
                 (29, "RunScriptFile trained.txt")], quit_after=33)


def check_horse(stage, ini):
    body = f'''set token to GetFormFromMod "{HORSE}" "00B9AD"
set fn to GetFormFromMod "{HORSE}" "00E986"
let value := Call fn
PrintToConsole "HGO-INSTALL %.0f" value
set value to hgo.Version
PrintToConsole "HGO-VERSION %.0f" value
set value to hgo.fSaddleBagsCapacity
PrintToConsole "HGO-CAPACITY %.0f" value
set value to Player.GetAVCurrentF token
PrintToConsole "HGO-LEVEL %.0f" value
set value to GetSkillCode token
if value >= 96 && value <= 254 && value == hgo.avSkillCode
    PrintToConsole "HGO-SKILL-BOUND"
endif
set book to GetFormFromMod "Oblivion.esm" "024544"
set value to GetBookSkillTaught book
if value == hgo.avSkillCode
    PrintToConsole "HGO-BOOK-BOUND"
endif
set trainer to GetFormFromMod "Oblivion.esm" "0545D9"
set value to GetTrainerSkill trainer
if value == hgo.avSkillCode
    PrintToConsole "HGO-TRAINER-BOUND"
endif
set horse to GetFormFromMod "Oblivion.esm" "02008C"
horse.Enable
horse.MoveTo Player 100 100 0
horse.SetOwnership
SetPlayersLastRiddenHorse horse
set value to GetModIndex "{HORSE}"
SetDebugMode 1 value'''
    later = f'''set token to GetFormFromMod "{HORSE}" "00B9AD"
set value to GetPlayerSkillUseF token
PrintToConsole "HGO-RIDING-XP %.3f" value'''
    (stage / "xp.txt").write_text(
        f"scn ReadHorseProgress\nref token\nfloat value\nbegin gamemode\n{later}\nend\n", encoding="ascii")
    run_game(stage, ini, "horse-gameplay", None, "GuestInput", body,
             ["HGO-INSTALL 1", "HGO-VERSION 1", "HGO-CAPACITY 500", "HGO-LEVEL 5",
              "HGO-SKILL-BOUND", "HGO-BOOK-BOUND", "HGO-TRAINER-BOUND",
              "HGO Whistle: Added follow package to", "HGO-RIDING-XP 0.050", "Game Saved"],
             declarations="ref token\nref fn\nref book\nref horse\nref trainer",
             later_commands=[(9, "RunScriptFile xp.txt"), (12, "save HorseProgress")],
             pad_script="wait:5;key:23", quit_after=16)
    run_game(stage, ini, "horse-reload", None, "HorseProgress", later,
             ["HGO-RIDING-XP 0.050"], declarations="ref token")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("game", "binary", "save", "stage"):
        parser.add_argument(arg, type=Path)
    parser.add_argument("--link", required=True, type=Path, help="unpacked LINK 1.4 release")
    parser.add_argument("--horse", required=True, type=Path, help="unpacked Horse Gameplay Overhaul 1.03")
    parser.add_argument("--controller", action="store_true", help="exercise riding and whistle controls with a simulated SDL controller")
    args = parser.parse_args()
    stage = args.stage.resolve()
    ini = stage_game(args.game, args.binary.resolve(), args.save, stage)
    for name in ("add-actor-values", "menuque"):
        shutil.copytree(HERE.parents[1] / "sdk/luau/examples" / name, stage / "native-mods" / name)
    data = stage / "Data"
    hashes = install(data, args.link, ["LINK.esp", "LINK.bsa", "LINK.ini", "LINK.cfg"])
    hashes.update(install(data, args.horse, [p.relative_to(args.horse) for p in args.horse.rglob("*") if p.is_file()]))
    plugins = stage / "Plugins.txt"
    # Exclude the optional demo's modal during the keyboard test in this copy.
    demo = "AddActorValues_example.esp"
    (data / demo).unlink(missing_ok=True)
    entries = plugins.read_text("latin1").splitlines() if plugins.exists() else []
    entries = [entry for entry in entries if entry.strip().lower() != demo.lower()]
    enabled = {entry.strip().lower() for entry in entries}
    entries.extend(mod for mod in ("LINK.esp", HORSE) if mod.lower() not in enabled)
    plugins.write_text("\n".join(entries) + "\n", encoding="latin1")
    check_horse(stage, ini)
    check_book_and_trainer(stage, ini)
    check_configuration(stage, ini)
    check_horse_menus(stage, ini)
    if args.controller:
        check_horse_controller(stage, ini)
    for path, original in hashes.items():
        if hashlib.sha256(path.read_bytes()).digest() != original:
            raise AssertionError(f"{path.name} changed during the game regression")


if __name__ == "__main__":
    main()
