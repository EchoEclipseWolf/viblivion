"""Run with a linked Windows x64 Release build and an in-world save.

python -I toolchain/tools/biped_attachments_test/run.py --game GAME --save SAVE.ess --work NEW_DIRECTORY
"""
import argparse
import json
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
TOOLCHAIN = HERE.parents[1]
sys.path.insert(0, str(TOOLCHAIN))
sys.path.insert(0, str(TOOLCHAIN / "obse-compat"))
import build_x64
from test_game import run_game, stage_game


def build_test_game(work):
    build = Path(build_x64.RELEASE_OUT)
    env = json.loads((build / "env.json").read_text())
    env.update(TEMP=str(work), TMP=str(work))
    compiler = Path(env["VCToolsInstallDir"]) / "bin/Hostx64/x64"
    inputs = (build / "link.rsp").read_text().splitlines()
    # Use this checkout's attachment code even if the last linked build predates the fix.
    for name in ("MiddleHighProcess.cpp", "BipedAnim.cpp", "TESObjectREFR.cpp", "FpsUnlock.cpp"):
        unit, = build_x64.collect({"Oblivion"}, name)
        original = Path(unit.src)
        link_entry = f'"{unit.obj}"'
        if inputs.count(link_entry) != 1:
            raise RuntimeError(f"Expected one Release link input for {name}")
        unit.obj = str(work / original.with_suffix(".obj").name)
        unit.dep = str(work / original.with_suffix(".json").name)
        inputs[inputs.index(link_entry)] = f'"{unit.obj}"'
        if name == "FpsUnlock.cpp":
            source = original.read_text(encoding="utf-8-sig")
            for anchor, replacement in [
                ("void FpsUnlock::HarnessTick()", '#include "check_attachments.inl"\nvoid FpsUnlock::HarnessTick()'),
                ("            if (s_pLoopScript)\n", "            CheckBipedAttachments();\n            if (s_pLoopScript)\n"),
            ]:
                if source.count(anchor) != 1:
                    raise RuntimeError(f"Frame harness changed: {anchor}")
                source = source.replace(anchor, replacement)
            unit.includes += [str(original.parent), str(HERE)]
            unit.src = str(work / name)
            Path(unit.src).write_text(source, encoding="utf8")
        subprocess.run(unit.args(str(compiler / "cl.exe")), cwd=work, env=env, check=True)
    binary = work / "Oblivion.exe"
    (work / "link.rsp").write_text("\n".join(inputs))
    delay = ["SDL2.dll", "OpenAL32.dll", "winmm.dll", "version.dll", "wsock32.dll"]
    delay += [dll.name for dll in (TOOLCHAIN / "ffmpeg/bin").glob("*.dll")]
    subprocess.run([str(compiler / "link.exe"), "/nologo", "/machine:x64", "/subsystem:windows",
                    "/opt:ref", "/opt:icf", f"/out:{binary}", "@link.rsp",
                    *[f"/delayload:{dll}" for dll in delay]], cwd=work, env=env, check=True)
    return binary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("game", "save", "work"):
        parser.add_argument("--" + arg, required=True, type=Path)
    args = parser.parse_args()
    work = args.work.resolve()
    if work.is_relative_to(args.game.resolve()):
        parser.error("Use a new work directory outside the game installation")
    work.mkdir(parents=True, exist_ok=False)
    binary = build_test_game(work)
    stage = work / "game"
    ini = stage_game(args.game, binary, args.save, stage)
    run_game(stage, ini, "bow-torch", None, "GuestInput", "",
             ["PASS: rebuilt bow on BackWeapon, original torch on Torch before and after unequip"],
             quit_after=15)


if __name__ == "__main__":
    main()
