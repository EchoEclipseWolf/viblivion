"""Exercise the installed sample, its provider, page reload and preferences across launches."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

probe, framework = map(Path, sys.argv[1:])
sdk = Path(__file__).resolve().parents[3] / "sdk"
with tempfile.TemporaryDirectory() as folder:
    stage = Path(folder)
    exe = shutil.copy2(probe, stage)
    mods = stage / "native-mods"
    provider = mods / "framework"
    provider.mkdir(parents=True)
    shutil.copy2(framework, provider)
    shutil.copy2(sdk / "native/examples/framework/mod.ini", provider)
    notebook = mods / "notebook"
    shutil.copytree(sdk / "luau/examples/world-notebook", notebook)
    for mode in ("mod-page", "mod-page-restored"):
        script = notebook / "res/main.luau"
        script.write_bytes((sdk / "luau/examples/world-notebook/res/main.luau").read_bytes())
        subprocess.run([exe, mode], cwd=stage, check=True, timeout=20)
