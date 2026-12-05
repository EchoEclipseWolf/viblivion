"""Package ID order, staged priority changes, asset reload and restart persistence."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

with tempfile.TemporaryDirectory() as tmp:
    stage = Path(tmp)
    exe = shutil.copy2(sys.argv[1], stage)
    for folder, ident in [("last-folder", "a"), ("first-folder", "z")]:
        package = stage / "native-mods" / folder
        texture = package / "assets/textures/Item.dds"
        texture.parent.mkdir(parents=True)
        texture.write_text(ident)
        (package / "mod.ini").write_text(f"id={ident}\nversion=1.0\ntype=assets\n")
        if ident == "z":
            for path in ("meshes/test.nif", "sound/fx/test.wav", "menus/prefabs/test.xml"):
                other = package / "assets" / path
                other.parent.mkdir(parents=True)
                other.write_text(ident)
    for action in ("asset-edit", "asset-restored"):
        subprocess.run([exe, action], cwd=stage, check=True)

    mods = stage / "native-mods"
    for name in ("native", "script", "failed"):
        package = mods / name
        art = package / "assets/textures"
        art.mkdir(parents=True)
        (art / f"{name}.dds").write_text(name)
        if name == "native":
            manifest = Path(__file__).resolve().parents[3] / "sdk/native/examples/framework/mod.ini"
            shutil.copy2(manifest, package)
            shutil.copy2(sys.argv[2], package)
        else:
            (package / "mod.ini").write_text(f"id=test.{name}\nversion=1.0\nruntime=viblivion.luau@1.0\n")
            (package / "res").mkdir()
            (package / "res/main.luau").write_text("return {}" if name == "script" else 'error("failed startup")')
    for action in ("code-assets-edit", "code-assets-restarted"):
        subprocess.run([exe, action], cwd=stage, check=True)
