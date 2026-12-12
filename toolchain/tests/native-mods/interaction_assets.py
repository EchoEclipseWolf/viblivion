"""Windows save regression for active equipment, MP3 audio and modal menu presentation."""
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import zlib

sys.path.insert(0, str(Path(__file__).resolve().parent))
from resident_assets import archived_file, prepare, put, set_key


def field(tag, data):
    return struct.pack("<4sH", tag, len(data)) + data


def record(tag, form, data):
    return struct.pack("<4sIIII", tag, len(data), 0, form, 0) + data


def voice_files(archive):
    with archive.open("rb") as stream:
        _, _, offset, flags, folders, _, _, name_size, _ = struct.unpack("<4s8I", stream.read(36))
        stream.seek(offset)
        counts = [struct.unpack("<QII", stream.read(16))[1] for _ in range(folders)]
        records = []
        for count in counts:
            stream.read(stream.read(1)[0])
            for _ in range(count):
                _, size, offset = struct.unpack("<QII", stream.read(16))
                records.append((size, offset))
        names = stream.read(name_size).split(b"\0")
        files = sorted((size & 0x3fffffff, size, offset) for (size, offset), name in zip(records, names)
                       if name.lower().endswith(b".mp3"))
        audio = []
        for length, size, offset in (files[-1], files[-15]):
            stream.seek(offset)
            data = stream.read(length)
            audio.append(zlib.decompress(data[4:]) if bool(size & 0x40000000) != bool(flags & 4) else data)
        return audio


def fixtures(stage, assets):
    data = stage / "Data"
    master = field(b"HEDR", struct.pack("<fII", 0.8, 2, 0x801))
    master += field(b"MAST", b"Oblivion.esm\0") + field(b"DATA", bytes(8))
    sound = record(b"SOUN", 0x185dd3, field(b"EDID", b"UIQuestUpdate\0") +
                   field(b"FNAM", b"voice\\probe\\stream.wav\0") + field(b"SNDX", bytes(12)))
    esp = record(b"TES4", 0, master) + struct.pack("<4sI4sII", b"GRUP", 20+len(sound), b"SOUN", 0, 0) + sound
    put(data / "AssetPriorityFixture.esp", esp)
    for root, mp3 in zip((data, assets), voice_files(data / "Oblivion - Voices1.bsa")):
        put(root / "sound/voice/probe/stream.mp3", mp3)
    music = sorted((data / "Music/Explore").glob("*.mp3"))
    for track in (data / "Music").rglob("*.mp3"):
        target = assets / track.relative_to(data)
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(music[0] if track != music[0] else music[1], target)
    put(assets / "meshes/armor/leather/shield.nif",
        archived_file(data / "Oblivion - Meshes.bsa", "meshes/armor/iron/shield.nif"))
    for filename in ("skeleton.nif", "idle.kf"):
        logical = "meshes/creatures/rat/" + filename
        put(assets / logical, archived_file(data / "Oblivion - Meshes.bsa", logical))
    for path in ("menus/container_menu.xml", "menus/dialog/dialog_menu.xml"):
        original = archived_file(data / "Oblivion - Misc.bsa", path)
        for root, value in ((data, b"12"), (assets, b"45")):
            put(root / path, original.replace(b"</class>", b"</class>\n<wrapwidth>"+value+b"</wrapwidth>", 1))


def play(stage, ini, dialog=False, rig=False):
    menu = 1009 if dialog else 1008
    base = "000aed40" if dialog else "000975f6"
    opening = (f"scn InteractionCheck\nref target\nshort step\nfloat elapsed\nfloat value\nbegin gamemode\n"
               f"if step == 0\nlet target := player.PlaceAtMe {base} 1 90 0\nset step to 1\n"
               "elseif step == 1\nlet elapsed := elapsed + GetSecondsPassed\nif elapsed > 1\n"
               "target.Activate player 1\nset step to 2\nendif\nendif\nend\n")
    (stage / "values.txt").write_text(opening +
        f'begin menumode {menu}\nlet value := GetMenuFloatValue "wrapwidth" {menu}\n'
        'PrintToConsole "style %.0f" value\nend\n')
    if rig:
        (stage / "values.txt").write_text(
            "scn RigCheck\nref rat\narray_var bounds\nfloat extent\nbegin gamemode\n"
            "if rat == 0\nlet rat := player.PlaceAtMe 00066a05 1 180 0\n"
            "rat.SetAV Aggression 0\nrat.StopCombat\nelse\n"
            "let bounds := rat.GetBoundingBox\nif eval (ar_Size bounds) > 0\n"
            'let extent := bounds["extent"]["z"]\nPrintToConsole "rig %i %.2f" rat extent\n'
            "endif\nendif\nend\n")
    trace_file = stage / "Harness.log"
    start = trace_file.stat().st_size if trace_file.exists() else 0
    (stage / "native-mods/preferences.ini").unlink(missing_ok=True)
    pad = ["wait:1", "con:player.equipitem 00047ac8", "wait:2",
           *(["wait:22"] if dialog else ["con:playsound 00185dd3", "wait:2"]), "log",
           "key:57", "wait:0.6", "lb", "wait:0.7", "down", "right", "a", "b", "b", "wait:2", "log",
           "key:57", "right", "a", "b", "b", "wait:2", "log", "quit"]
    (stage / "interaction-pad.txt").write_text(";".join(pad))
    for key, value in {"sHarnessPadScript":"@interaction-pad.txt", "sHarnessLoadSave":"F11 Smoke",
                       "bUseMyGamesDirectory":"0", "sLocalSavePath":"Saves\\", "sHarnessShots":"",
                       "sHarnessConsole":"1:RunScriptLoop values.txt", "bHarnessConsoleLog":"1",
                       "bHarnessAlwaysActive":"1", "fHarnessQuitAfter":"55"}.items():
        ini = set_key(ini, "General", key, value)
    ini = set_key(ini, "Archive", "bInvalidateOlderFiles", "1")
    (stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = subprocess.SW_HIDE
    subprocess.run([stage / "Oblivion.exe"], cwd=stage, env=dict(os.environ, VIBLIVION_ALLOW_MULTI="1"),
                   startupinfo=startup, timeout=100, check=True)
    with trace_file.open("rb") as stream:
        stream.seek(start)
        trace = stream.read().decode("latin1")
    log = (stage / "RHI.log").read_text(errors="replace")
    if rig:
        ids = re.findall(r"queued actor rig ([\dA-F]+) Creatures\\Rat\\Skeleton.nif", log, re.I)
        assert len(ids) == 2 and len(set(ids)) == 1, ids
        snapshots = []
        last = None
        for line in trace.splitlines():
            match = re.search(r"con: rig ([\dA-F]+) ([\d.]+)", line, re.I)
            if match:
                last = match.groups()
            if "pad log:" in line:
                snapshots.append(last)
                last = None
        assert len(snapshots) == 3 and all(row and row[0].upper() == ids[0] and float(row[1]) > 0
                                           for row in snapshots), snapshots
        print("Reattached the same living rat with a valid physical bound after both rig changes", flush=True)
        return
    values = []
    for marker in re.findall(r"con: style (\d+)", trace):
        if not values or values[-1] != marker:
            values.append(marker)
    assert values == ["45","12","45"], (menu, values)
    owners = re.findall(r"pad log: .*?menu (\d+) ", trace)
    assert owners == [str(menu)] * 3, (menu, owners)
    if not dialog:
        assert log.count("Mods: refreshed music ") >= 2
        assert log.count("Mods: refreshed equipped mesh on 00000014") >= 2
        voices = re.findall(r"refreshed voice .*? on sound (\d+) \((\d+) bytes\), playing at byte (\d+)", log)
        assert len(voices) == 2 and voices[0][0] == voices[1][0] and voices[0][1] != voices[1][1], voices
        assert 0 < int(voices[0][2])/int(voices[0][1]) < int(voices[1][2])/int(voices[1][1]), voices
    print(f"Interaction menu {menu} retained state and displayed {values}", flush=True)


if __name__ == "__main__":
    game, stage = (Path(arg).resolve() for arg in sys.argv[1:])
    assets = prepare(game, stage) / "assets"
    fixtures(stage, assets)
    ini = (game / "Oblivion.ini").read_bytes().decode("latin1")
    play(stage, ini)
    play(stage, ini, dialog=True)
    play(stage, ini, rig=True)
