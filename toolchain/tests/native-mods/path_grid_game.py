"""Render an added, overridden and deleted PGRD in a disposable Windows game."""
import argparse
import mmap
from pathlib import Path
import shutil
import struct

from PIL import Image

from diagnostic_game import prepare, run


CELL = 0x231AD  # TestingHall has no path grid in Oblivion.esm.
ADD = "PathGridAdd.esp"
OVERRIDE = "PathGridOverride.esp"
DELETE = "PathGridDelete.esp"


def testing_hall(master):
    def find(raw, start, end):
        while start < end:
            tag, size, _, form = struct.unpack_from("<4sIII", raw, start)
            if tag == b"GRUP":
                if form in (2, 3) or raw[start + 8:start + 12] == b"CELL":
                    result = find(raw, start + 20, start + size)
                    if result:
                        return result
                start += size
            else:
                if tag == b"CELL" and form == CELL:
                    return raw[start:start + 20 + size]
                start += 20 + size

    with master.open("rb") as file, mmap.mmap(file.fileno(), 0, access=mmap.ACCESS_READ) as raw:
        result = find(raw, 0, len(raw))
    if not result:
        raise ValueError("TestingHall cell missing from Oblivion.esm")
    return result


def fixture(cell, name):
    def field(tag, data):
        return struct.pack("<4sH", tag, len(data)) + data

    def record(tag, form, data, flags=0):
        return struct.pack("<4sIIII", tag, len(data), flags, form, 0) + data

    def group(label, kind, data):
        return struct.pack("<4sI4sII", b"GRUP", len(data) + 20, label, kind, 0) + data

    # Preferred points have an odd integral Z. Two rows of nodes would obscure each other,
    # so replace the red pair with a blue triangle in the second plugin.
    nodes = [(140, -1300, -196), (370, -1300, -196)]
    if name == OVERRIDE:
        nodes = [(140, -1300, -195), (370, -1300, -195), (255, -1150, -145)]
    if name == DELETE:
        nodes = []
    points = b"".join(struct.pack("<fffB3x", *point, len(nodes) - 1) for point in nodes)
    links = b"".join(struct.pack("<H", j) for i in range(len(nodes)) for j in range(len(nodes)) if i != j)
    data = field(b"DATA", struct.pack("<H", len(nodes)))
    if points:
        data += field(b"PGRP", points) + field(b"PGRR", links)
    pgrd = record(b"PGRD", 0x01000800, data, 0x20 if name == DELETE else 0)
    label = struct.pack("<I", CELL)
    children = group(label, 6, group(label, 9, pgrd))
    subblock = group(struct.pack("<I", 8), 3, cell + children)
    block = group(struct.pack("<I", 9), 2, subblock)
    header = field(b"HEDR", struct.pack("<fII", 1.0, 7, 0x801))
    masters = ["Oblivion.esm"] if name == ADD else ["Oblivion.esm", ADD]
    for master in masters:
        header += field(b"MAST", master.encode("ascii") + b"\0") + field(b"DATA", bytes(8))
    return record(b"TES4", 0, header) + group(b"CELL", 0, block)


def colors(stage, shot):
    with Image.open(stage / f"Pad_{shot}.png") as image:
        w, h = image.size
        region = image.crop((w // 12, h // 8, 11 * w // 12, 7 * h // 8)).convert("RGB")
        red = blue = yellow = 0
        for count, (r, g, b) in region.getcolors(region.width * region.height):
            if r > 220 and max(g, b) < 35:
                red += count
            if b > 220 and max(r, g) < 35:
                blue += count
            if min(r, g) > 160 and b < 65 and abs(r - g) < 42:
                yellow += count
        return red, blue, yellow


def exercise(game, stage):
    plugins = (game / "Plugins.txt").read_text()
    cell = testing_hall(stage / "Data/Oblivion.esm")
    enter = ["wait:1", "con:coc TestingHall", "wait:2", "con:player.setangle z 0",
             "con:player.setangle x 0", "wait:0.5"]
    for name, active in ((ADD, [ADD]), (OVERRIDE, [ADD, OVERRIDE]), (DELETE, [ADD, DELETE])):
        (stage / "Data" / name).write_bytes(fixture(cell, name))
        (stage / "Plugins.txt").write_text(plugins.rstrip() + "\n" + "\n".join(active) + "\n")
        steps = enter + ["capture:before", "key:41", "wait:0.5", "capture:visible"]
        if name == ADD:
            # TPG samples the native graph on activation. Toggle it afresh for each console capture.
            steps += ["con:SetPathEdgeExists 0 1 0", "wait:0.4", "capture:cut",
                      "con:SetPathEdgeExists 0 1 1", "wait:0.4", "capture:restored",
                      "key:42", "wait:0.5", "capture:modCut",
                      # Toggle the probe off and on within a single F11 visit. A staged
                      # toggle would leave the cut in place when the menu closes.
                      "key:57", "wait:0.5", "lb", "right", "right", "a", "wait:0.5",
                      "capture:probeDisabled", "a", "b", "b", "wait:0.5", "capture:modRestored",
                      "key:42", "con:tpg", "key:41", "wait:0.4", "capture:consoleCut",
                      "con:tpg", "key:42", "con:tpg", "wait:0.4", "capture:console", "con:tpg"]
        elif name == OVERRIDE:
            steps += ["key:42", "wait:0.5", "capture:triangleCut", "key:42", "wait:0.5",
                      "capture:triangleRestored", "key:41"]
        else:
            steps += ["key:42", "key:41"]
        steps += ["wait:0.5", "capture:hidden", "quit"]
        prefix = name.removesuffix(".esp") + "_"
        steps = [s.replace("capture:", "capture:" + prefix) if s.startswith("capture:") else s for s in steps]
        run(game, stage, steps)
        off, on, hidden = [colors(stage, prefix + shot) for shot in ("before", "visible", "hidden")]
        print(f"{name} (red, blue, yellow pixels): off={off} on={on} hidden={hidden}", flush=True)
        assert max(off[:2] + hidden[:2]) < 100
        if name == DELETE:
            assert max(on[:2]) < 100 and on[2] < off[2] + 60
        else:
            color = int(name == OVERRIDE)
            assert on[color] > 1500 and on[1 - color] < 100 and on[2] > off[2] + 60
        if name == ADD:
            cut, restored, console = [colors(stage, prefix + s) for s in ("cut", "restored", "console")]
            print(f"cut={cut} restored={restored} console={console}", flush=True)
            assert cut[0] > 1500 and cut[2] + 60 < on[2]
            assert restored[2] > cut[2] + 60 and console[0] > 1500
            mod_cut, mod_restore = [colors(stage, prefix + s) for s in ("modCut", "modRestored")]
            print(f"Independent Luau edit: cut={mod_cut} restored={mod_restore}", flush=True)
            assert mod_cut[0] > 1500 and mod_cut[2] + 60 < restored[2]
            assert mod_restore[0] > 1500 and mod_restore[2] > mod_cut[2] + 60
            console_cut = colors(stage, prefix + "consoleCut")
            assert console_cut[0] > 1500 and console[2] > console_cut[2] + 60
        if name == OVERRIDE:
            cut = colors(stage, prefix + "triangleCut")
            restored = colors(stage, prefix + "triangleRestored")
            print(f"Independent edit of override: cut={cut} restored={restored}", flush=True)
            assert cut[1] > 1500 and off[2] + 60 < cut[2] < on[2] - 40
            assert restored[1] > 1500 and restored[2] > cut[2] + 40

    # Keep the same request active through an interior/exterior transition in both directions.
    courtyard = ["con:cow AnvilWorld -48 -8", "wait:2", "con:player.setpos x -194790",
                 "con:player.setpos y -31970", "con:player.setpos z 440",
                 "con:player.setangle z 321", "con:player.setangle x 14", "wait:1"]
    run(game, stage, ["wait:1", "key:41"] + courtyard + ["capture:AnvilExterior02",
        "con:coc TestingHall", "wait:2", "capture:emptyInterior"] + courtyard +
        ["capture:AnvilReturned", "key:41", "wait:0.5", "capture:AnvilHidden", "quit"])
    for shot in ("AnvilExterior02", "AnvilReturned"):
        red, blue, yellow = colors(stage, shot)
        print(f"{shot}: {(red, blue, yellow)}", flush=True)
        assert min(red, blue) > 500 and yellow > 80
    for shot in ("emptyInterior", "AnvilHidden"):
        assert max(colors(stage, shot)[:2]) < 100


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="portable game with F11 Smoke.ess and the current executable")
    parser.add_argument("output", type=Path, help="new directory outside the source game")
    args = parser.parse_args()
    game, stage = args.game.resolve(), args.output.resolve()
    pack = prepare(game, stage)
    (pack / "mod.ini").unlink()
    pack.rmdir()
    examples = Path(__file__).resolve().parents[3] / "sdk/luau/examples"
    for name in ("path-grid-viewer", "path-edge-probe"):
        shutil.copytree(examples / name, stage / "native-mods" / name)
    exercise(game, stage)
