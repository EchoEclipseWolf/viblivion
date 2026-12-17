"""Exercise the shipped Hero's Path package in the real native host and Luau VM."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile


with tempfile.TemporaryDirectory() as tmp:
    stage = Path(tmp)
    exe = shutil.copy2(sys.argv[1], stage)
    source = Path(__file__).resolve().parents[3] / "sdk/luau/examples/heros-path"
    shutil.copytree(source, stage / "native-mods/heros-path")
    (stage / "native-mods/heros-path/config.ini").write_text(
        "[towns]\nextra = Missing.esp|123ABC, BadEntry, Optional City.esp|001234\n", encoding="ascii")
    subprocess.run([exe, "heros-path"], cwd=stage, check=True, timeout=45)
