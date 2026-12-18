"""Exercise the native menus in an isolated copy of the Windows F11 Smoke QA game.

Usage: python -I toolchain/tests/menu_shortcuts.py <qa game> <built Oblivion.exe> <new staging directory>
"""
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import harness


def counts(trace, item):
    pattern = rf"con: GetItemCount >> ([\d.]+)\n[^\n]*pad con: player.GetItemCount {item}\b"
    return [int(float(n)) for n in re.findall(pattern, trace, re.I)]


def main(game, binary, stage):
    if stage.is_relative_to(game):
        raise ValueError("Use a new staging directory outside the game installation")
    stage.mkdir(parents=True, exist_ok=False)
    harness.junction(str(stage / "Data"), str(game / "Data"))
    (stage / "Saves").mkdir()
    shutil.copy2(game / "Saves/F11 Smoke.ess", stage / "Saves/Fixture.ess")
    for name in ("BlendSettings.ini", "DLCList.txt", "Oblivion_default.ini", "Plugins.txt"):
        if (game / name).is_file():
            shutil.copy2(game / name, stage / name)
    for name in ("viblivion", "VkShaders", "glyphs"):
        for root in (game, binary.parent):
            if (root / name).is_dir():
                shutil.copytree(root / name, stage / name, dirs_exist_ok=True)
    shutil.copy2(binary, stage / "Oblivion.exe")
    env = dict(os.environ, VIBLIVION_ALLOW_MULTI="1", VIBLIVION_USER_DIR=str(stage))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = subprocess.SW_HIDE

    def run(name, steps, config=None, merchant=None):
        script = f"{name}.txt"
        (stage / script).write_text("\n".join(["wait:1", "con:set gamehour to 12", *steps, "quit"]))
        commands = ""
        if merchant:
            (stage / "merchant.txt").write_text(
                "scn Shop\nref vendor\nbegin gamemode\n"
                f'let vendor := GetFormFromMod "Oblivion.esm" "{merchant}"\n'
                "vendor.Activate player 1\nend\n")
            commands = "12:RunScriptFile merchant.txt"
        shutil.copy2(config or game / "Oblivion.ini", stage / "Oblivion.base.ini")
        # The mouse coordinates below refer to the second Apparel row in this save.
        harness.write_ini(stage, "Fixture", 65, 0, "1216x896", [
            "General:sLocalSavePath=Saves\\", "General:bHarnessConsoleLog=1", "General:bHarnessGodMode=0",
            "General:sHarnessShots=", "General:sHarnessTour=", "General:bHarnessPadTest=0", "General:bSaveOnTravel=0",
            "Display:iUIScale=100", "Display:bNativeResolution=0", "General:sHarnessConsole=" + commands,
            "General:sHarnessPadScript=@" + script])
        subprocess.run([stage / "Oblivion.exe"], cwd=stage, env=env, startupinfo=startup, check=True, timeout=240)
        log = (stage / "Harness.log").rename(stage / f"{name}-Harness.log")
        trace = log.read_text(errors="replace")
        assert "pad script: quit" in trace, log
        print(name, "completed", flush=True)
        return trace

    hoods = "con:player.GetItemCount 7101c"
    gold = "con:player.GetItemCount F"
    inventory = ["con:player.removeallitems", "con:player.additem 7101c 9", "key:3c", "wait:0.6"]
    trace = run("drops", [*inventory, "down", "shot:drop-pad", "LS+X", hoods, "key:1c+2a+1d", hoods,
                          "shot:drop-keys", "key:1c+36+9d", hoods, "RB+X", hoods])
    assert counts(trace, "7101c") == [8, 7, 6, 0], trace

    mouse = ["cursor:0.19:0.35", "cursor:0.21:0.35", "mouse:down"]
    trace = run("clicks", [*inventory, *mouse, "mouse:up+1d", hoods, *mouse, "mouse:up+36+9d", hoods,
                           *mouse, "mouse:up+2a+b8", hoods])
    assert counts(trace, "7101c") == [9, 8, 0], trace

    trace = run("chest", ["con:player.removeallitems", "con:player.additem 7101c 8",
                          "con:player.placeatme 000086C1 1 75 0", "wait:1", "activate:container",
                          "LT", "wait:0.7", "down", "shot:store", "LB+A", hoods, "RB+A", hoods, "RT", "wait:0.5",
                          "shot:take", "A", "B", "key:1c+1d", hoods, "key:1c+36", hoods])
    assert "pad A: [pad hints] menu 1016 " in trace, trace
    assert counts(trace, "7101c") == [7, 0, 1, 8], trace

    # Rebind only the transfer modifier, close Controls to save, then restart for the sale.
    run("bindings", ["start", "down*3", "A", "wait:0.8", 'con:ClickMenuButton "#8" 1015', "wait:0.6",
                     "X", "RB*4", "up*3", "right", "A", "wait:0.5", "LS", "shot:bound", "B", "B", "wait:0.4"])
    saved = stage / "Oblivion.ini"
    assert "MenuTransferOne=001DFF08" in saved.read_text(encoding="latin1")
    trade = ["con:player.moveto 0001d15e", "wait:3", "con:player.removeallitems",
             "con:player.additem F 10000", "con:player.additem 7101c 7", "wait:9",
             'con:ClickMenuButton "#8" 1009', "wait:1.5", "shot:buy", "LT", "wait:0.8"]
    trace = run("sales", [*trade, "shot:sell", "LS+A", hoods, gold, "key:1c+9d", hoods, gold, "shot:sell-keys",
                          "down:RB", "A", "up:RB", hoods, gold], saved, "0001D15E")
    assert counts(trace, "7101c") == [6, 5, 0], trace
    assert counts(trace, "F") == [10001, 10002, 10007], trace

    trace = run("spells", ["con:player.moveto 0001fbac", "wait:3", "con:player.additem F 10000",
                           "wait:10", 'con:ClickMenuButton "#16" 1009', "wait:1", "shot:spells", gold,
                           "LB+A", gold, "RB+A", gold, "key:1c+1d", gold, "key:1c+36", gold,
                           "shot:spell-keys", "A"], merchant="0001FBAC")
    amounts = counts(trace, "F")
    assert len(amounts) == 5 and all(a > b for a, b in zip(amounts, amounts[1:])), trace
    assert "pad A: [pad hints] menu 1001 " in trace, trace
    print("Passed inventory, container, rebinding, barter and spell purchase checks.")


if __name__ == "__main__":
    main(*(Path(p).resolve() for p in sys.argv[1:]))
