"""Windows in-game test for changing a placed mesh, a playing WAV and an open menu."""
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import wave
import zlib

# Support the same isolated Python invocation as asset_game.py.
sys.path.insert(0, str(Path(__file__).resolve().parent))
from asset_game import prepare, set_key


def archived_file(archive, logical_path):
    """Read one fixture from the player's own Oblivion BSA."""
    with archive.open("rb") as stream:
        tag, version, offset, flags, folders, _, _, name_bytes, _ = struct.unpack("<4s8I", stream.read(36))
        if tag != b"BSA\0" or version != 103:
            raise ValueError(f"Expected an Oblivion BSA: {archive}")
        stream.seek(offset)
        counts = [struct.unpack("<QII", stream.read(16))[1] for _ in range(folders)]
        records = []
        for count in counts:
            folder = stream.read(stream.read(1)[0]).rstrip(b"\0").decode("latin1").replace("\\", "/")
            for _ in range(count):
                _, size, offset = struct.unpack("<QII", stream.read(16))
                records.append((folder, size, offset))
        for (folder, size, offset), name in zip(records, stream.read(name_bytes).split(b"\0")):
            if f"{folder}/{name.decode('latin1')}".lower() == logical_path.lower():
                stream.seek(offset)
                payload = stream.read(size & 0x3FFFFFFF)
                compressed = bool(size & 0x40000000) != bool(flags & 4)
                return zlib.decompress(payload[4:]) if compressed else payload
    raise ValueError(f"Missing {logical_path} in {archive}")


def put(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)


INVENTORY = Path("menus/main/inventory_menu.xml")
PREFAB = Path("menus/prefabs/resident_marker.xml")
OTHER_MENUS = [Path(f"menus/main/{name}_menu.xml") for name in ("magic", "stats", "hud_main", "hud_info")]
WAV = Path("sound/fx/ui/ui_questupdate.wav")
LOCKPICK = Path("meshes/clutter/key/lockpick.nif")


def fixtures(stage, assets):
    data = stage / "Data"
    mesh = archived_file(data / "Oblivion - Meshes.bsa", "meshes/clutter/goldcoin01.nif")
    put(assets / LOCKPICK, mesh)
    for dest, seconds in ((data, 40), (assets, 52)):
        path = dest / WAV
        path.parent.mkdir(parents=True, exist_ok=True)
        with wave.open(str(path), "wb") as output:
            output.setparams((1, 2, 11000, 0, "NONE", "not compressed"))
            output.writeframes(bytes(2 * 11000 * seconds))
    return archived_file(data / "Oblivion - Misc.bsa", INVENTORY.as_posix())


def menu_fixture(stage, assets, xml, mode):
    data = stage / "Data"
    def root_with(child, source=xml):
        assert b"</class>" in source
        return source.replace(b"</class>", b"</class>\n" + child, 1)

    package_marker = b"<_m>45</_m>"
    game_marker = b"<_m>12</_m>"
    if mode == "prefab":
        (assets / INVENTORY).unlink(missing_ok=True)
        include = b'<include src="resident_marker.xml"/>'
        put(data / INVENTORY, root_with(include))
        for path in OTHER_MENUS:
            original = archived_file(data / "Oblivion - Misc.bsa", path.as_posix())
            put(data / path, root_with(include, original))
        put(data / PREFAB, game_marker)
        put(assets / PREFAB, package_marker)
    else:
        (assets / PREFAB).unlink(missing_ok=True)
        put(assets / INVENTORY, root_with(package_marker))
        if mode == "missing-include":
            put(data / INVENTORY, root_with(b'<include src="resident_missing.xml"/>'))
        else:
            put(data / INVENTORY, root_with(game_marker))


def play(stage, ini, mode):
    (stage / "resident-values.txt").write_text(
        'scn ResidentValues\nfloat marker\nfloat previous\nbegin menumode\n'
        'let marker := GetMenuFloatValue "_m" 1002\nif marker != previous\n'
        'PrintToConsole "mark %.0f" marker\nlet previous := marker\nendif\nend\n')
    check = ["wait:2", "log"]
    steps = [
        "wait:1", "con:player.placeatme 0000000a 1 100 0", "wait:1", "key:3c",
        "wait:1", "con:playsound UIQuestUpdate", *check,
        "key:57", "wait:0.6", "lb", "wait:0.7", "down", "right", "a", "b", "b", *check,
        "key:57", "right", "a", "b", "b", *check,
        "key:57", "up", "right", "right", "a", "b", "b", *check, "quit",
    ]
    (stage / "resident-pad.txt").write_text(";".join(steps))
    (stage / "native-mods/preferences.ini").unlink(missing_ok=True)
    for k, v in {"sHarnessPadScript": "@resident-pad.txt", "sHarnessLoadSave": "F11 Smoke",
                 "bUseMyGamesDirectory": "0", "sLocalSavePath": "Saves\\", "sHarnessShots": "",
                 "sHarnessConsole": "1:RunScriptLoop resident-values.txt", "bHarnessConsoleLog": "1", "bHarnessAlwaysActive": "1",
                 "fHarnessQuitAfter": "75"}.items():
        ini = set_key(ini, "General", k, v)
    ini = set_key(ini, "Archive", "bInvalidateOlderFiles", "1")
    (stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
    harness = stage / "Harness.log"
    start = harness.stat().st_size if harness.exists() else 0
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = subprocess.SW_HIDE
    subprocess.run([stage / "Oblivion.exe"], cwd=stage, env=dict(os.environ, VIBLIVION_ALLOW_MULTI="1"),
                   startupinfo=startup, timeout=130, check=True)
    with harness.open("rb") as stream:
        stream.seek(start)
        trace = stream.read().decode("latin1")
    rhi = (stage / "RHI.log").read_text(errors="replace")
    assert "pad script: quit" in trace
    values = []
    marker = None
    for line in trace.splitlines():
        value = re.search(r"con: mark (\d+)", line)
        if value:
            marker = value[1]
        if "pad log:" in line:
            values.append(marker)
    expected = ["45", "45", "45", "45"] if mode == "missing-include" else ["45", "12", "45", "12"]
    assert values == expected, (mode, values)
    focus = re.findall(r"pad log: .*?InventoryMenu focus ([^\r\n]+)", trace)
    assert len(focus) == 4 and len(set(focus)) == 1 and "id 1010" in focus[0], focus
    mesh = re.findall(r"refreshed placed mesh (\w+) Clutter\\Key\\Lockpick.NIF \(radius ([\d.]+)\)", rhi, re.I)
    assert len(mesh) == 3 and len({ref for ref, _ in mesh}) == 1, mesh
    loose, package, disabled = [float(radius) for _, radius in mesh]
    assert loose == disabled and loose > 0 and package > 0 and abs(loose - package) > 1, mesh
    wav = re.findall(r"refreshed WAV [^\n]*?ui_questupdate.wav on sound (\d+) \((\d+) bytes\), playing at byte (\d+)", rhi, re.I)
    assert len({handle for handle, _, _ in wav}) == 1, wav
    assert [int(size) for _, size, _ in wav] == [880000, 1144000, 880000], wav
    progress = [int(cursor) / int(size) for _, size, cursor in wav]
    assert 0 < progress[0] < progress[1] < progress[2] < 1, progress
    assert rhi.count("Mods: refreshed menu menus/main/inventory_menu.xml") == (1 if mode == "missing-include" else 3)
    for path in OTHER_MENUS:
        rebuilds = rhi.count(f"Mods: refreshed menu {path.as_posix()}")
        if mode == "prefab":
            assert rebuilds >= 3, (path, rebuilds)
        else:
            assert rebuilds == 0, (path, rebuilds)
    if mode == "missing-include":
        assert rhi.count("Mods: kept current menu") == 2
    print(f"{mode} passed: menu {values}, mesh radii {loose}/{package}/{disabled}, WAV handle {wav[0][0]}", flush=True)


if __name__ == "__main__":
    game, stage = (Path(arg).resolve() for arg in sys.argv[1:])
    pack = prepare(game, stage)
    # The resident tests use vanilla records. asset_game.prepare also stages a Plugins.txt for its ESP test.
    (stage / "Plugins.txt").write_bytes((game / "Plugins.txt").read_bytes())
    assets = pack / "assets"
    xml = fixtures(stage, assets)
    ini = (game / "Oblivion.ini").read_bytes().decode("latin1")
    for mode in ("root", "prefab", "missing-include"):
        menu_fixture(stage, assets, xml, mode)
        play(stage, ini, mode)
