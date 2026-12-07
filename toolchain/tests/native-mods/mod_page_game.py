"""Exercise the shipped World Notebook through F11 on a disposable Windows game and save."""
import argparse
from pathlib import Path
import shutil
import sys

from PIL import Image
sys.path.insert(0, str(Path(__file__).resolve().parent))
from diagnostic_game import prepare, run

sdk = Path(__file__).resolve().parents[3] / "sdk"

def setup(game, stage, exe, framework):
    pack = prepare(game, stage)
    (pack / "mod.ini").unlink()
    pack.rmdir()
    (stage / "Plugins.txt").write_bytes((game / "Plugins.txt").read_bytes())
    shutil.copy2(exe, stage / "Oblivion.exe")
    provider = stage / "native-mods/framework"
    provider.mkdir()
    shutil.copy2(framework, provider / "windows-x64.dll")
    shutil.copy2(sdk / "native/examples/framework/mod.ini", provider)
    shutil.copytree(sdk / "luau/examples/world-notebook", stage / "native-mods/notebook")

def add_read_only_fixture(stage):
    fixture = stage / "native-mods/notes"
    (fixture / "res").mkdir(parents=True, exist_ok=True)
    (fixture / "mod.ini").write_text("id=test.notes\nversion=1.0\nruntime=viblivion.luau@1.0\n"
                                     "requires=example.world-notebook@1.0\nrequires_service=viblivion.mod-page@1.0")
    (fixture / "res/main.luau").write_text("""
local page = require("viblivion.mod-page")
for i = 1, 45 do assert(page.status("line" .. i, "Journal entry " .. i)) end
assert(page.progress("end", "End of journal", 1))
return {}
""")

def accent_pixels(path):
    with Image.open(path) as image:
        w, h = image.size
        region = image.crop((w * 2 // 5, h // 4, w * 9 // 10, h * 3 // 4)).convert("RGB")
        return sum(count for count, (r, g, b) in region.getcolors(region.width * region.height)
                   if abs(r - 194) < 5 and abs(g - 164) < 5 and abs(b - 45) < 5)

def exercise(game, stage):
    add_read_only_fixture(stage)
    run(game, stage, [
        "wait:1", "key:57", "wait:0.5", "lb", "down", "right", "down", "wait:0.4",
        "capture:empty", "a", "a", "wait:0.5", "capture:filled",
        "down", "a", "a", "b",  # open, type 'a', cancel
        "a", "right", "a", "wait:0.4", "capture:keyboard",  # type 'b'
        "down", "down", "down", "down", "right", "right", "right", "right", "a",  # Done
        "down", "right", "right", "b",  # adjust Visit goal, then return to the mod list
        "down", "right", "capture:notesTop", "down", "down", "down", "down", "down",
        "capture:notesEnd", "up", "up", "up", "capture:notesReturn",
        "b", "up", "b", "wait:0.5",  # select World Notebook again and commit on close
        "key:57", "wait:0.4", "capture:committed", "right", "down", "down", "a",
        "key:2e", "key:0e", "key:20", "key:1c", "b", "b", "quit",
    ])
    prefs = (stage / "native-mods/preferences.ini").read_text()
    assert "text.name=" + b"My travelsbd".hex() in prefs and "option.goal=7" in prefs, prefs
    with Image.open(stage / "Pad_notesEnd.png") as end, Image.open(stage / "Pad_notesTop.png") as top:
        # The only full-width gold bar on this read-only page is after all 45 entries.
        def bar_length(image):
            w, h = image.size
            region = image.crop((w * 2 // 5, h // 4, w * 9 // 10, h * 19 // 20)).convert("RGB")
            return max(sum(abs(r - 194) < 5 and abs(g - 164) < 5 and abs(b - 45) < 5
                           for r, g, b in region.crop((0, y, region.width, y + 1)).getdata())
                       for y in range(region.height))
        assert bar_length(end) > end.width // 3 and bar_length(top) < top.width // 4
        with Image.open(stage / "Pad_notesReturn.png") as back:
            assert bar_length(back) < back.width // 4
    empty, filled = [accent_pixels(stage / f"Pad_{name}.png") for name in ("empty", "filled")]
    assert filled > empty + 75, (empty, filled)
    print(f"World Notebook passed. Accent pixels before and after recording two visits: {empty}, {filled}.")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("game", "output", "exe", "framework"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    game, stage = args.game.resolve(), args.output.resolve()
    setup(game, stage, args.exe, args.framework)
    exercise(game, stage)
