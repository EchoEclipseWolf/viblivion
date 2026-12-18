"""Exercise the native menus in an isolated copy of the Windows F11 Smoke QA game.

Usage: python -I toolchain/tests/menu_shortcuts.py <qa game> <built Oblivion.exe> <new staging directory>
"""
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "obse-compat"))
from test_game import run_game, set_key, stage_game


def counts(trace, item):
    pattern = rf"con: GetItemCount >> ([\d.]+)\n[^\n]*pad con: player.GetItemCount {item}\b"
    return [int(float(n)) for n in re.findall(pattern, trace, re.I)]


def main(game, binary, stage):
    ini = stage_game(game, binary, game / "Saves/F11 Smoke.ess", stage)
    # The mouse coordinates below refer to the second Apparel row in this save.
    for key, value in {"iSize W": "1216", "iSize H": "896", "iUIScale": "100", "bNativeResolution": "0"}.items():
        ini = set_key(ini, "Display", key, value)
    for key, value in {"MenuTransferOne": "001DFF04", "MenuTransferAll": "002AFF05",
                       "MenuDropOne": "001DFF08", "MenuDropAll": "0038FF05"}.items():
        ini = set_key(ini, "Controls", key, value)

    def run(name, steps, config=ini, merchant=None):
        script = f"{name}.txt"
        (stage / script).write_text("\n".join(["wait:1", *steps, "quit"]))
        commands = []
        if merchant:
            (stage / "merchant.txt").write_text(
                "scn Shop\nref vendor\nbegin gamemode\n"
                f'let vendor := GetFormFromMod "Oblivion.esm" "{merchant}"\n'
                "vendor.Activate player 1\nend\n")
            commands.append((12, "RunScriptFile merchant.txt"))
        return run_game(stage, config, name, None, "GuestInput", "set gamehour to 12",
                        ["pad script: quit"], later_commands=commands, quit_after=65, pad_script="@" + script)

    hoods = "con:player.GetItemCount 7101c"
    gold = "con:player.GetItemCount F"
    inventory = ["con:player.removeallitems", "con:player.additem 7101c 9", "key:3c", "wait:0.6"]
    trace = run("drops", [*inventory, "down", "capture:drop-pad", "LS+X", hoods, "key:1c+2a+1d", hoods,
                          "capture:drop-keys", "key:1c+36+9d", hoods, "RB+X", hoods])
    assert counts(trace, "7101c") == [8, 7, 6, 0], trace

    mouse = ["cursor:0.19:0.35", "cursor:0.21:0.35", "mouse:down"]
    trace = run("clicks", [*inventory, *mouse, "mouse:up+1d", hoods, *mouse, "mouse:up+36+9d", hoods,
                           *mouse, "mouse:up+2a+b8", hoods])
    assert counts(trace, "7101c") == [9, 8, 0], trace

    trace = run("chest", ["con:player.removeallitems", "con:player.additem 7101c 8",
                          "con:player.placeatme 000086C1 1 75 0", "wait:1", "activate:container",
                          "LT", "wait:0.7", "down", "capture:store", "LB+A", hoods, "RB+A", hoods, "RT", "wait:0.5",
                          "capture:take", "A", "B", "key:1c+1d", hoods, "key:1c+36", hoods])
    assert "pad A: [pad hints] menu 1016 " in trace, trace
    assert counts(trace, "7101c") == [7, 0, 1, 8], trace

    # Rebind only the transfer modifier, close Controls to save, then restart for the sale.
    run("bindings", ["start", "down*3", "A", "wait:0.8", 'con:ClickMenuButton "#8" 1015', "wait:0.6",
                     "X", "RB*4", "up*3", "right", "A", "wait:0.5", "LS", "capture:bound", "B", "B", "wait:0.4"])
    saved = (stage / "Oblivion.ini").read_text(encoding="latin1").replace("\n", "\r\n")
    assert "MenuTransferOne=001DFF08" in saved
    trade = ["con:player.moveto 0001d15e", "wait:3", "con:player.removeallitems",
             "con:player.additem F 10000", "con:player.additem 7101c 7", "wait:9",
             'con:ClickMenuButton "#8" 1009', "wait:1.5", "capture:buy", "LT", "wait:0.8"]
    trace = run("sales", [*trade, "capture:sell", "LS+A", hoods, gold, "key:1c+9d", hoods, gold, "capture:sell-keys",
                          "down:RB", "A", "up:RB", hoods, gold], saved, "0001D15E")
    assert counts(trace, "7101c") == [6, 5, 0], trace
    assert counts(trace, "F") == [10001, 10002, 10007], trace

    trace = run("spells", ["con:player.moveto 0001fbac", "wait:3", "con:player.additem F 10000",
                           "wait:10", 'con:ClickMenuButton "#16" 1009', "wait:1", "capture:spells", gold,
                           "LB+A", gold, "RB+A", gold, "key:1c+1d", gold, "key:1c+36", gold,
                           "capture:spell-keys", "A"], merchant="0001FBAC")
    amounts = counts(trace, "F")
    assert len(amounts) == 5 and all(a > b for a, b in zip(amounts, amounts[1:])), trace
    assert "pad A: [pad hints] menu 1001 " in trace, trace
    print("Passed inventory, container, rebinding, barter and spell purchase checks.")


if __name__ == "__main__":
    main(*(Path(p).resolve() for p in sys.argv[1:]))
