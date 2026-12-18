"""Exercise the guest DLL or Luau AAV addon in a disposable game installation."""

import argparse
import hashlib
import math
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys

from test_probe import build_fixture

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "tools"))
from test_ini import set_key


def copy_asset(source, target):
    if Path(source).suffix.lower() == ".bsa":
        try:
            os.link(source, target)
            return target
        except OSError:
            pass
    return shutil.copy2(source, target)


def stage_game(game, binary, save, stage):
    game = game.resolve()
    if stage.is_relative_to(game):
        raise ValueError("Choose a new stage outside the source game directory")
    stage.mkdir(parents=True, exist_ok=False)
    shutil.copytree(game / "Data", stage / "Data", copy_function=copy_asset,
                    ignore=shutil.ignore_patterns("OBSE", "TES4Edit Cache"))
    for name in ("BlendSettings.ini", "DLCList.txt", "Oblivion_default.ini", "Plugins.txt"):
        if (game / name).is_file():
            shutil.copy2(game / name, stage / name)
    for name in ("viblivion", "VkShaders", "glyphs"):
        if (game / name).is_dir():
            shutil.copytree(game / name, stage / name)
        source = binary.parent / name
        if source.is_dir() and source.resolve() != (game / name).resolve():
            shutil.copytree(source, stage / name, dirs_exist_ok=True)
    shutil.copy2(binary, stage / ("Oblivion.exe" if os.name == "nt" else "Oblivion64"))
    (stage / "Saves").mkdir()
    shutil.copy2(save, stage / "Saves/GuestInput.ess")
    if save.with_suffix(".obse").is_file():
        shutil.copy2(save.with_suffix(".obse"), stage / "Saves/GuestInput.obse")
    ini = game / "Oblivion.ini"
    if not ini.is_file():
        ini = game / "Oblivion_default.ini"
    return ini.read_text(encoding="latin1").replace("\n", "\r\n")


def run_game(stage, base_ini, name, dll, save, script_body, markers, write_save=None,
             declarations="", later_commands=(), quit_after=8, save_after=3, pad_script=""):
    script = f"scn GuestRegression\nfloat value\n{declarations}\nbegin gamemode\n{script_body}\nend\n"
    (stage / "guest-check.txt").write_text(script, encoding="ascii")
    commands = "1:RunScriptFile guest-check.txt"
    if write_save:
        commands += f";{save_after}:save {write_save}"
    for seconds, command in later_commands:
        commands += f";{seconds}:{command}"
    settings = {"bUseMyGamesDirectory": "0", "sLocalSavePath": "Saves\\",
                "sHarnessConsole": commands, "sHarnessLoadSave": save, "fHarnessQuitAfter": str(quit_after),
                "bHarnessAlwaysActive": "1", "bHarnessConsoleLog": "1", "sHarnessShots": "",
                "sHarnessPadScript": pad_script, "sHarnessTour": "", "bHarnessPadTest": "0",
                "SIntroSequence": "", "bSaveOnTravel": "0"}
    ini = base_ini
    for key, value in settings.items():
        ini = set_key(ini, "General", key, value)
    ini = set_key(ini, "Display", "bFull Screen", "0")
    (stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
    env = dict(os.environ, VIBLIVION_ALLOW_MULTI="1", VIBLIVION_USER_DIR=str(stage))
    for key in ("PYTHON", "WORKER", "DLL"):
        env.pop("VIBLIVION_OBSE_GUEST_" + key, None)
    if dll:
        env.update(VIBLIVION_OBSE_GUEST_PYTHON=sys.executable, VIBLIVION_OBSE_GUEST_WORKER=str(HERE / "worker.py"),
                   VIBLIVION_OBSE_GUEST_DLL=str(dll))
    startup = None
    binary = "Oblivion64"
    if os.name == "nt":
        binary = "Oblivion.exe"
        startup = subprocess.STARTUPINFO()
        startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
        startup.wShowWindow = subprocess.SW_HIDE
    subprocess.run([str(stage / binary)], cwd=stage, env=env, startupinfo=startup, check=True, timeout=240)
    if not (stage / "Harness.log").is_file():
        raise RuntimeError(f"No Harness.log in {stage}. Check for another running game instance.")
    trace = (stage / "Harness.log").read_text(errors="replace")
    for log in ("Harness.log", "obse.log"):
        original = stage / log
        if original.is_file():
            original.rename(stage / f"{name}-{log}")
    for marker in markers:
        if marker not in trace:
            raise RuntimeError(f"Missing {marker!r}. See {stage / (name + '-Harness.log')}")
        print(marker, flush=True)
    return trace


def aav_chunk(data):
    """Locate the AAV plugin chunk of the actual .obse co-save."""
    signature, fmt, _, _, _, plugin_count = struct.unpack_from("<4sIHHII", data)
    if (signature, fmt) != (b"OBSE", 1):
        raise ValueError("Unexpected OBSE header")
    pos = 20
    for _ in range(plugin_count):
        base, count, length = struct.unpack_from("<III", data, pos)
        pos += 12
        end = pos + length
        if end > len(data):
            raise ValueError("Truncated OBSE plugin chunk")
        if base == 0x4000:
            return pos, end, count
        pos = end
    raise ValueError("Missing AAV chunk at opcode base 0x4000")


def aav_records(path):
    data = path.read_bytes()
    pos, end, count = aav_chunk(data)
    records = []
    for _ in range(count):
        kind, version, size = struct.unpack_from("<III", data, pos)
        pos += 12
        if pos + size > end:
            raise ValueError("Truncated AAV record")
        records.append((kind, version, data[pos:pos + size]))
        pos += size
    if pos != end:
        raise ValueError("Unexpected data after AAV records")
    return records


def check_archive(stage, ini, dll):
    saves = stage / "Saves"
    shutil.copy2(saves / "GuestAdded.ess", saves / "GuestMixed.ess")
    data = bytearray((saves / "GuestAdded.obse").read_bytes())
    start, end, count = aav_chunk(data)
    # AAV's NPC record has four fields: parent form, AV code, part and value.
    payload = struct.pack("<IIIf", 0x12345, 256, 0, 3.5)
    npc = struct.pack("<III", int.from_bytes(b"ACAV", "big"), 0x0100FF00, len(payload)) + payload
    struct.pack_into("<II", data, start - 8, count + 1, end - start + len(npc))
    data[end:end] = npc
    mixed = saves / "GuestMixed.obse"
    mixed.write_bytes(data)
    run_game(stage, ini, "aav-preserve", dll, "GuestMixed",
             'set value to player.ModAVModC 256 "max" 1\nPrintToConsole "GUEST-INACTIVE %.2f" value',
             ["GUEST-INACTIVE 0.00"], "GuestPreserved")
    if aav_records(saves / "GuestPreserved.obse") != aav_records(mixed):
        raise AssertionError("The unsupported AAV block changed during a game load and save")
    print("Preserved mixed player and NPC records byte-for-byte", flush=True)


def check_example(stage, ini, dll, example):
    name = "AddActorValues_example.esp"
    installed = stage / "Data" / name
    original_hash = hashlib.sha256(example.read_bytes()).hexdigest()
    shutil.copy2(example, installed)
    with (stage / "Plugins.txt").open("a", encoding="ascii") as plugins:
        plugins.write(f"\n{name}\n")
    # Suppress the example quest's introductory popup so the game clock keeps
    # advancing through the full ten-second duration of the original spell.
    cast = f'''set demoQuest to GetFormFromMod "{name}" "002357"
StopQuest demoQuest
set demoSpell to GetFormFromMod "{name}" "00235F"
set demoToken to GetFormFromMod "{name}" "000804"
set value to IsFormValid demoSpell
PrintToConsole "DEMO-SPELL %.0f" value
set value to IsFormValid demoToken
PrintToConsole "DEMO-TOKEN %.0f" value
if demoSpell
    player.Cast demoSpell player
endif'''
    if not dll:
        cast = f'''set dynamicToken to GetFormFromMod "{name}" "000805"
set value to player.ModAVModF dynamicToken "max" 20
PrintToConsole "AAV-DYNAMIC %.2f" value
set value to player.GetAVC 19
set value to value + player.GetAVC 30
set value to value + player.GetAVC 12
PrintToConsole "AAV-EXPECTED-BASE %.2f" value
''' + cast
    # The harness clock is wall time. Allow the effect to run its full game
    # duration on a software Vulkan driver before taking the second save.
    expiry = 65 if os.name != "nt" else 18
    trace = run_game(stage, ini, "aav-example", dll, "GuestInput", cast, ["DEMO-SPELL 1", "DEMO-TOKEN 1"],
             write_save="DemoActive", declarations="ref demoQuest\nref demoSpell\nref demoToken\nref dynamicToken",
             later_commands=[(expiry, "save DemoExpired")], quit_after=expiry+3,
             save_after=5 if os.name != "nt" else 3)
    if not dll:
        def number(pattern, output):
            match = re.search(pattern + r"([-+]?\d+(?:\.\d+)?)", output)
            if not match:
                raise AssertionError(f"Missing {pattern!r} in game output")
            return float(match[1])

        baseline = number("AAV-EXPECTED-BASE ", trace)
        active = number(r"AAV Fortify Static Test AV: Fortifying for '[^']*' to a value of ", trace)
        restored = number(r"AAV Fortify Static Test AV: Restoring for '[^']*' to a value of ", trace)
        if (baseline <= 0 or not math.isclose(active, baseline + 100, abs_tol=.01)
                or not math.isclose(restored, baseline, abs_tol=.01) or number("AAV-DYNAMIC ", trace) != 20):
            raise AssertionError(f"Calculated base {baseline}, fortify {active}, restore {restored}")
        reload_trace = run_game(stage, ini, "aav-luau-reload", None, "DemoActive",
                                'set value to player.GetAVModC 256 "max"\nPrintToConsole "AAV-SAVED-MAX %.2f" value\n'
                                'set value to player.GetAVCurrentC 256\nPrintToConsole "AAV-SAVED-CURRENT %.2f" value\n'
                                f'set dynamicToken to GetFormFromMod "{name}" "000805"\n'
                                'set value to player.GetAVCurrentF dynamicToken\nPrintToConsole "AAV-DYNAMIC-RELOAD %.2f" value',
                                ["AAV-SAVED-MAX 100.00", "AAV-DYNAMIC-RELOAD 20.00"], declarations="ref dynamicToken")
        if not math.isclose(number("AAV-SAVED-CURRENT ", reload_trace), active, abs_tol=.01):
            raise AssertionError("Fresh process did not reproduce the spell's calculated value")
        if hashlib.sha256(installed.read_bytes()).hexdigest() != original_hash:
            raise AssertionError("The installed example ESP changed")
        print(f"ESP SHA-256 {original_hash}. Base {baseline}, fortified {active}, restored {restored}.", flush=True)
        return
    active = aav_records(stage / "Saves/DemoActive.obse")
    expired = aav_records(stage / "Saves/DemoExpired.obse")
    pcav = int.from_bytes(b"PCAV", "big")
    expected = (pcav, 0x0100FF00, struct.pack("<Ifff", 256, 100., 0., 0.))
    if expected not in active or expired != active[:1]:
        raise AssertionError(f"Unexpected AAV records during/after the demo spell: {active!r}, {expired!r}")
    print("Original example spell added 100 and removed its player record after expiry", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="source portable QA installation")
    parser.add_argument("binary", type=Path, help="built x64 game executable")
    parser.add_argument("save", type=Path, help="input .ess save")
    parser.add_argument("stage", type=Path, help="new output directory")
    parser.add_argument("--aav", type=Path, help="also test a save/relaunch using the original DLL")
    parser.add_argument("--example", type=Path, help="also cast the example ESP's static fortify spell")
    parser.add_argument("--luau", action="store_true", help="test the Luau addon with the unchanged --example ESP")
    args = parser.parse_args()
    if args.luau and (args.aav or not args.example):
        parser.error("--luau requires --example and a DLL-free test")
    if args.example and not (args.aav or args.luau):
        parser.error("--example requires --aav or --luau")
    stage = args.stage.resolve()
    ini = stage_game(args.game, args.binary.resolve(), args.save, stage)
    if args.luau:
        package = HERE.parents[1] / "sdk/luau/examples/add-actor-values"
        shutil.copytree(package, stage / "native-mods/add-actor-values")
        check_example(stage, ini, None, args.example)
        return
    fixture = build_fixture(stage)
    run_game(stage, ini, "fixture", fixture, "GuestInput",
             'set value to ReadFixtureValue\nPrintToConsole "GUEST-SCALAR %.2f" value',
             ["GUEST-SCALAR 32.75"])
    if not args.aav:
        return
    dll = args.aav.resolve()
    run_game(stage, ini, "aav-add", dll, "GuestInput",
             'set value to player.ModActorValueModC 256 "max" 100\nPrintToConsole "GUEST-ADD %.2f" value',
             ["GUEST-ADD 100.00"], "GuestAdded")
    head = int.from_bytes(b"HEAD", "big")
    pcav = int.from_bytes(b"PCAV", "big")
    records = aav_records(stage / "Saves/GuestAdded.obse")
    assert (stage / "Saves/GuestAdded.ess").stat().st_size > 0
    assert [r[0] for r in records] == [head, pcav], records
    assert records[1][1:] == (0x0100FF00, struct.pack("<Ifff", 256, 100.0, 0, 0)), records[1]
    run_game(stage, ini, "aav-reload", dll, "GuestAdded",
             'set value to player.ModAVModC 256 "max" 0\nPrintToConsole "GUEST-RELOAD %.2f" value\n'
             'set value to player.ModActorValueModC 256 "max" -100\nPrintToConsole "GUEST-REMOVE %.2f" value',
             ["GUEST-RELOAD 100.00", "GUEST-REMOVE 0.00"], "GuestRemoved")
    assert [r[0] for r in aav_records(stage / "Saves/GuestRemoved.obse")] == [head]
    print(f"Verified on-disk PCAV round-trip across two game processes in {stage}")
    check_archive(stage, ini, dll)
    if args.example:
        check_example(stage, ini, dll, args.example)


if __name__ == "__main__":
    main()
