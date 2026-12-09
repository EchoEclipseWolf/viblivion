"""Exercise Horse Gameplay Overhaul's released MenuQue callbacks in the full game."""

from test_game import run_game
from test_menuque import query_file


def check_horse_menus(stage, ini):
    # Open the ESP's actual saddlebag reference. Two vanilla repair hammers weigh two.
    setup_bag = '''set bag to GetFormFromMod "Horse Gameplay Overhaul.esp" "0015B9"
set hammer to GetFormFromMod "Oblivion.esm" "00000C"
bag.AddItem hammer 2
bag.Activate Player'''
    query_file(stage, "bag.txt", '''set value to GetMenuFloatValue "user14" 1008
PrintToConsole "HGO-BAG-CAPACITY %.0f" value
set value to GetMenuFloatValue "user13" 1008
PrintToConsole "HGO-BAG-WEIGHT %.0f" value
set value to hgo.fSaddleBagsCurrent
PrintToConsole "HGO-BAG-QUEST-WEIGHT %.0f" value
DisableKey 256
set value to IsKeyDisabled 256
PrintToConsole "HGO-BAG-INPUT-BEFORE %.0f" value
ClickMenuButton "#33" 1008''')
    query_file(stage, "closed.txt", '''set value to IsKeyDisabled 256
PrintToConsole "HGO-BAG-INPUT-AFTER %.0f" value''')
    run_game(stage, ini, "horse-saddlebags", None, "GuestInput", setup_bag,
             ["HGO-BAG-CAPACITY 500", "HGO-BAG-WEIGHT 2", "HGO-BAG-QUEST-WEIGHT 2",
              "HGO-BAG-INPUT-BEFORE 1", "HGO-BAG-INPUT-AFTER 0"],
             declarations="ref bag\nref hammer",
             later_commands=[(4, "RunScriptFile bag.txt"), (7, "RunScriptFile closed.txt")],
             quit_after=11)

    # Save an installed HGO quest with no horse. Give the first opening a vanilla
    # horse fixture, then restore the saved empty saddlebag state in this process.
    setup_empty = '''set hgo.rSaddleBagsHorse to 0
set hgo.fSaddleBagsCurrent to 0
set demo to GetFormFromMod "AddActorValues_example.esp" "002357"
if demo
    StopQuest demo
endif'''
    setup_horse = '''set horse to GetFormFromMod "Oblivion.esm" "02008C"
set hgo.rSaddleBagsHorse to horse
set hgo.fSaddleBagsCurrent to 17'''
    (stage / "select-horse.txt").write_text(
        f"scn SelectTestHorse\nref horse\nbegin gamemode\n{setup_horse}\nend\n", encoding="ascii")
    path = r"inv_background\inv_extra_data\horse_encumbrance_"
    icon = f'set value to tile_GetFloat "{path}icon\\visible" 1002'
    query_file(stage, "widget.txt", f'''{icon}
PrintToConsole "HGO-WIDGET-VISIBLE %.0f" value
let label := GetMenuStringValue "{path}max\\string" 1002
PrintToConsole "HGO-WIDGET-MAX %z" label
let label := GetMenuStringValue "{path}text\\string" 1002
PrintToConsole "HGO-WIDGET-CURRENT %z" label''')
    query_file(stage, "reopen.txt", f'''{icon}
PrintToConsole "HGO-WIDGET-RELOADED %.0f" value''')
    run_game(stage, ini, "horse-inventory", None, "GuestInput", setup_empty,
             ["HGO-WIDGET-VISIBLE 2", "HGO-WIDGET-MAX 500", "HGO-WIDGET-CURRENT 17", "HGO-WIDGET-RELOADED 1"],
             declarations="ref demo", write_save="HorseMenuBaseline", save_after=2,
             later_commands=[(4, "RunScriptFile select-horse.txt"), (6, "OpenInventory"),
                             (9, "RunScriptFile widget.txt"), (11, "load HorseMenuBaseline"),
                             (20, "OpenInventory"), (23, "RunScriptFile reopen.txt")],
             quit_after=27)
