"""Windows visual regression. Pass a portable QA game with F11 Smoke.ess and a new output directory."""
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import zlib

from PIL import Image, ImageChops

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from test_ini import set_key

PACKAGE = (250, 0, 220)
LOOSE = (0, 240, 40)
MISSING = (255, 0, 255)


def fixture_esp(master, icon):
    # Keep the equipped shield's other fields and its original form ID.
    with master.open("rb") as stream:
        while header := stream.read(20):
            tag, size = struct.unpack_from("<4sI", header)
            if tag == b"GRUP" and header[8:12] == b"ARMO":
                break
            stream.seek(size - (20 if tag == b"GRUP" else 0), 1)
        else:
            raise ValueError("Missing armor group")
        end = stream.tell() + size - 20
        while stream.tell() < end:
            tag, size, flags, form = struct.unpack_from("<4sIII", stream.read(20))
            body = stream.read(size)
            if tag == b"ARMO" and form == 0x47AC8:
                break
        else:
            raise ValueError("Missing Rough Leather Shield")
    if flags & 0x40000:
        body = zlib.decompress(body[4:])

    def field(tag, data):
        return struct.pack("<4sH", tag, len(data)) + data

    def record(tag, form, data):
        return struct.pack("<4sIIII", tag, len(data), 0, form, 0) + data

    offset = 0
    fields = []
    while offset < len(body):
        tag, size = struct.unpack_from("<4sH", body, offset)
        value = body[offset + 6:offset + 6 + size]
        if tag in (b"ICON", b"ICO2"):
            value = b"Clutter\\" + icon.encode("ascii") + b"\0"
        elif tag == b"FULL":
            value = b"Rough Leather Shield (probe)\0"
        fields.append(field(tag, value))
        offset += 6 + size
    armor = record(b"ARMO", form, b"".join(fields))
    header = field(b"HEDR", struct.pack("<fII", 0.8, 2, 0x801))
    header += field(b"MAST", b"Oblivion.esm\0") + field(b"DATA", bytes(8))
    return record(b"TES4", 0, header) + struct.pack("<4sI4sII", b"GRUP", 20 + len(armor), b"ARMO", 0, 0) + armor


def prepare(game, stage):
    source = (game / "Data").resolve()
    if stage.is_relative_to(source) or stage.is_relative_to(game):
        raise ValueError("Choose an output directory outside the source game and Data directories")
    stage.mkdir(parents=True, exist_ok=False)
    shutil.copytree(source, stage / "Data", ignore=shutil.ignore_patterns("TES4Edit Cache", "OBSE"))
    for name in ("Oblivion.exe", "Oblivion_default.ini", "BlendSettings.ini", "DLCList.txt"):
        shutil.copy2(game / name, stage / name)
    for name in ("VkShaders", "VkShaderCache", "viblivion", "glyphs"):
        shutil.copytree(game / name, stage / name)
    (stage / "Saves").mkdir()
    shutil.copy2(game / "Saves/F11 Smoke.ess", stage / "Saves")
    (stage / "Plugins.txt").write_text((game / "Plugins.txt").read_text() + "\nAssetPriorityFixture.esp\n")
    pack = stage / "native-mods/paint"
    pack.mkdir(parents=True)
    (pack / "mod.ini").write_text("id=test.paint\nversion=1.0\ntype=assets\n")
    return pack


def play(stage, pack, ini, mode):
    data = stage / "Data"
    icon = "IconTest.dds" if mode == "missing" else "IconGold.dds"
    (data / "AssetPriorityFixture.esp").write_bytes(fixture_esp(data / "Oblivion.esm", icon))
    for ui in ("Menus", "Menus80", "Menus50"):
        folder = Path("Textures") / ui / "Icons/Clutter"
        package_art = pack / "assets" / folder
        package_art.mkdir(parents=True, exist_ok=True)
        Image.new("RGBA", (64, 64), (*PACKAGE, 255)).save(package_art / icon)
        loose = data / folder / icon
        if mode == "loose":
            loose.parent.mkdir(parents=True, exist_ok=True)
            Image.new("RGBA", (64, 64), (*LOOSE, 255)).save(loose)
        else:
            assert not loose.exists(), f"Expected baseline without {loose}"
    (stage / "native-mods/preferences.ini").unlink(missing_ok=True)
    steps = [
        "wait:1", "key:3c", "wait:1", f"shot:{mode}-mod",
        "key:57", "wait:0.5", "lb", "wait:0.5", "down", "right", "a", "b", "b", "wait:1", f"shot:{mode}-game",
        "key:57", "right", "a", "b", "b", "wait:1", f"shot:{mode}-restored",
        "key:57", "up", "right", "right", "a", "b", "b", "wait:1", f"shot:{mode}-disabled",
        "key:57", "right", "right", "a", "b", "b", "wait:1", f"shot:{mode}-enabled", "quit",
    ]
    (stage / "asset-pad.txt").write_text(";".join(steps))
    for key, value in {"sHarnessPadScript": "@asset-pad.txt", "sHarnessLoadSave": "F11 Smoke",
                       "bUseMyGamesDirectory": "0", "sLocalSavePath": "Saves\\", "sHarnessShots": "",
                       "sHarnessConsole": "", "bHarnessConsoleLog": "1", "bHarnessAlwaysActive": "1",
                       "fHarnessQuitAfter": "90"}.items():
        ini = set_key(ini, "General", key, value)
    ini = set_key(ini, "Archive", "bInvalidateOlderFiles", "1")
    (stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = subprocess.SW_HIDE
    subprocess.run([stage / "Oblivion.exe"], cwd=stage, env=dict(os.environ, VIBLIVION_ALLOW_MULTI="1"),
                   startupinfo=startup, timeout=130, check=True)

    shots = {}
    for shot in ("mod", "game", "restored", "disabled", "enabled"):
        with Image.open(stage / f"Pad_{mode}-{shot}.bmp") as capture:
            image = shots[shot] = capture.convert("RGB")
        colors = {rgb: count for count, rgb in image.getcolors(image.width * image.height)}
        wins = shot in ("mod", "restored", "enabled") or (mode == "missing" and shot == "game")
        for color, expected in [(PACKAGE, wins), (LOOSE, mode == "loose" and not wins),
                                (MISSING, mode == "missing" and shot == "disabled")]:
            assert (colors.get(color, 0) > 1000) == expected, (mode, shot, color, colors.get(color, 0))
    if mode == "bsa":
        mask = ImageChops.difference(shots["restored"], Image.new("RGB", image.size, PACKAGE))
        box = mask.convert("L").point(lambda value: 0 if value else 255).getbbox()
        original = shots["game"].crop(box)
        assert len(original.getcolors(original.width * original.height)) > 100
        assert ImageChops.difference(original, shots["disabled"].crop(box)).getbbox() is None
    print(f"{mode} passed", flush=True)


if __name__ == "__main__":
    game, stage = (Path(arg).resolve() for arg in sys.argv[1:])
    ini = (game / "Oblivion.ini").read_bytes().decode("latin1")
    pack = prepare(game, stage)
    for mode in ("bsa", "loose", "missing"):
        play(stage, pack, ini, mode)
