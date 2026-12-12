"""Windows game regression. Pass the QA game with both installed tools and a new output folder."""
import argparse
import csv
from pathlib import Path
import os
import re
import shutil
import statistics
import subprocess
import sys

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from asset_game import prepare, set_key


def stage_game(game, stage):
    pack = prepare(game, stage)
    (pack / "mod.ini").unlink()
    pack.rmdir()
    (stage / "Plugins.txt").write_bytes((game / "Plugins.txt").read_bytes())
    for name in ("script-activity", "actor-inspector"):
        shutil.copytree(game / "native-mods" / name, stage / "native-mods" / name)


def run(game, stage, pad, benchmark=False):
    (stage / "diagnostics.txt").write_text(";".join(pad))
    ini = (game / "Oblivion.ini").read_bytes().decode("latin1")
    settings = {
        "sHarnessPadScript": "@diagnostics.txt",
        "sHarnessLoadSave": "F11 Smoke",
        "bUseMyGamesDirectory": "0",
        "sLocalSavePath": "Saves\\",
        "sHarnessShots": "",
        "iHarnessShotMethod": "1",
        "sHarnessConsole": "",
        "bHarnessAlwaysActive": "1",
        "bHarnessConsoleLog": "1",
        "fHarnessQuitAfter": "80",
    }
    for key, value in settings.items():
        ini = set_key(ini, "General", key, value)
    if benchmark:
        ini = set_key(ini, "General", "bFPSLogFrames", "1")
        ini = set_key(ini, "Display", "iPresentInterval", "0")
        ini = set_key(ini, "Display", "iMaxFPS", "0")
    (stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = subprocess.SW_HIDE
    subprocess.run([stage / "Oblivion.exe"], cwd=stage, startupinfo=startup, timeout=115,
                   env=dict(os.environ, VIBLIVION_ALLOW_MULTI="1"), check=True)


SPAWN = [
    "wait:1", "con:coc testinghall", "wait:2",
    "con:player.placeatme 0004a938 1 420 0", "con:player.setangle z 11",
    "con:player.placeatme 0007babc 1 310 0",
    "wait:0.5", "con:tai", "con:player.setangle z 355", "wait:1"
]

# Exercise F10, Ctrl+F10, Shift+F10 and Alt+F10, then rebind the inspector in F11.
STEPS = SPAWN + [
    "capture:off", "key:44", "wait:2", "capture:time", "key:1d+44", "wait:1", "capture:calls",
    "key:2a+44", "capture:page", "key:1d+44", "key:38+44", "wait:1", "capture:both", "key:44", "capture:actors",
    "key:38+44", "capture:hidden", "key:57", "wait:1", "lb", "right", "down", "a", "capture:capture",
    "key:38+42", "capture:rebound", "down", "a", "key:57", "wait:1", "key:38+44", "capture:old",
    "key:38+42", "wait:1", "capture:new", "con:player.setangle z 15", "wait:1", "capture:rotated", "quit"
]

def image_runs(stage, name, rgb, minimum_width):
    """Read horizontal strokes of a given color in the final back buffer."""
    stroke = re.compile(b"(?:" + re.escape(bytes(rgb)) + b"){" + str(minimum_width).encode() + b",}")
    with Image.open(stage / ("Pad_" + name + ".png")) as image:
        width = image.width
        pixels = image.convert("RGB").tobytes()
    return [(match.start() // 3 % width, match.start() // (3 * width), len(match[0]) // 3)
            for match in stroke.finditer(pixels) if match.start() % 3 == 0]


def panels(stage, name):
    strokes = image_runs(stage, name, (207, 184, 112), 80)
    return [(x, y, w) for x, y, w in strokes
            if not any(abs(x1 - x) < 8 and y1 == y - 1 for x1, y1, _ in strokes)]


def check_panels(stage, name, count):
    found = panels(stage, name)
    if len(found) != count:
        raise AssertionError(f"{name}: expected {count} panel tops, got {found}")
    return found


def verify(stage):
    for name in ("off", "hidden", "old"):
        check_panels(stage, name, 0)
    for name in ("time", "calls", "page"):
        check_panels(stage, name, 1)
        if not image_runs(stage, name, (223, 191, 114), 3):
            raise AssertionError(f"missing profiler bars in {name}")
    check_panels(stage, "both", 3)
    check_panels(stage, "actors", 2)
    before = check_panels(stage, "new", 2)
    after = check_panels(stage, "rotated", 2)
    if abs(before[0][0] - after[0][0]) < 25:
        raise AssertionError("world labels stayed fixed when the camera turned")
    prefs = (stage / "native-mods/preferences.ini").read_text()
    if "option.display=1090" not in prefs or "option.stats=1" not in prefs:
        raise AssertionError("missing Alt+F8 or attribute preference")


def verify_restart(game, stage, benchmark=False):
    cycle = ["wait:3", "key:44", "key:38+42", "wait:3", "key:44", "key:38+42"]
    run(game, stage, SPAWN + [
        "capture:startup", "key:38+44", "capture:previous",
        "key:38+42", "wait:1", "capture:persisted",
        "key:44", "wait:2", "capture:combined",
    ] + (cycle * 3 if benchmark else []) + ["quit"], benchmark=benchmark)
    check_panels(stage, "startup", 0)
    check_panels(stage, "previous", 0)
    check_panels(stage, "persisted", 2)
    check_panels(stage, "combined", 3)


def frame_times(stage):
    """Compare the settled two seconds before each of the last six F10 toggles."""
    with (stage / "FPSFrames.csv").open() as file:
        frames = [(float(r["t_ms"]) / 1000, float(r["frame_ms"])) for r in csv.DictReader(file)
                  if r["in_world"] == "1"]
    log = (stage / "Harness.log").read_text(errors="replace").splitlines()
    end = next(float(line.split()[0]) for line in reversed(log) if "pad script: quit" in line)
    transitions = [float(line.split()[0]) for line in log if "pad key 44 (before)" in line][-6:]
    if len(transitions) != 6 or not frames:
        raise AssertionError("incomplete benchmark")
    # Harness.log uses absolute ticks and the CSV uses seconds since the first frame.
    origin = end - frames[-1][0]
    for state, times in (("both visible", transitions[::2]), ("both hidden", transitions[1::2])):
        samples = [ms for t, ms in frames if any(0.2 < edge - origin - t < 2.2 for edge in times)]
        median = statistics.median(samples)
        p95 = statistics.quantiles(samples, n=20)[18]
        print(f"{state}, {len(samples)} frames, median {median:.3f} ms, p95 {p95:.3f} ms")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--benchmark", action="store_true")
    args = parser.parse_args()
    game, stage = args.game.resolve(), args.output.resolve()
    stage_game(game, stage)
    run(game, stage, STEPS)
    verify(stage)
    verify_restart(game, stage, args.benchmark)
    if args.benchmark:
        frame_times(stage)
    print("Passed overlay rendering, independent toggles, camera movement and restart checks.")
