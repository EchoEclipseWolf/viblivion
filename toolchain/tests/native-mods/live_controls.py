"""Exercise both shipped examples across three launches against a disposable install."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

probe, spell, framework, journal = map(Path, sys.argv[1:])
sdk = Path(__file__).resolve().parents[3] / "sdk"
with tempfile.TemporaryDirectory() as temp:
    stage = Path(temp)
    exe = shutil.copy2(probe, stage)
    mods = stage / "native-mods"
    for name, library in [("spell-discount", spell), ("framework", framework), ("journal", journal)]:
        dest = mods / name
        dest.mkdir(parents=True)
        shutil.copy2(sdk / "native/examples" / name / "mod.ini", dest)
        shutil.copy2(library, dest)
    carry = mods / "strength-capacity"
    shutil.copytree(sdk / "luau/examples/strength-capacity", carry)
    broken = mods / "invalid"
    shutil.copytree(carry, broken)
    manifest = broken / "mod.ini"
    manifest.write_text(manifest.read_text().replace("example.strength-capacity", "example.invalid-modifier"))
    script = broken / "res/main.luau"
    script.write_text(script.read_text().replace("return {}", 'error("rollback")'))
    for phase in ["edit", "reload", "restored"]:
        result = subprocess.run([exe, "controls-" + phase], text=True, capture_output=True)
        assert result.returncode == 0, result.stdout + result.stderr
        assert ("world entry 1" in result.stdout) == (phase != "reload"), result.stdout
    assert (mods / "preferences.ini").is_file()
