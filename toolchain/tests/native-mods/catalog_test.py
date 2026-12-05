from pathlib import Path
import json
import shutil
import subprocess
import sys
import tempfile
import zipfile

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from mod_catalog_demo import generate


def main(probe, host, *libraries):
    with tempfile.TemporaryDirectory() as tmp:
        stage = Path(tmp)
        fixture = stage / "fixture"
        stable, *_ = generate(fixture)
        # Each archive includes the advertised manifest so the specific archive check must reject it.
        bad = fixture / "bad-zips"
        bad.mkdir()
        manifest = f"id = {stable['id']}\nversion = {stable['version']}\ntype = assets\n"
        for i, name in enumerate(("../escaped.txt", "CON.txt", "a\\b", "x:stream", "/root.txt", "mismatch", "link", "duplicate")):
            with zipfile.ZipFile(bad / f"{i}.zip", "w") as z:
                z.writestr("mod.ini", manifest if name != "mismatch" else "id=other\nversion=1.0\n")
                if name == "link":
                    info = zipfile.ZipInfo("pointer")
                    info.create_system = 3
                    info.external_attr = 0o120777 << 16
                    z.writestr(info, "../escaped.txt")
                elif name == "duplicate":
                    z.writestr("INFO", "one")
                    z.writestr("info", "two")
                elif name != "mismatch":
                    # ZipInfo normalizes Windows backslashes before writing.
                    info = zipfile.ZipInfo("entry")
                    info.filename = name
                    z.writestr(info, "")
        subprocess.run([probe, fixture, stage / "mod-catalog"], check=True)
        exe = stage / Path(host).name
        shutil.copyfile(host, exe)
        exe.chmod(0o755)

        live = stage / "live"
        live.mkdir()
        live_host = shutil.copy2(exe, live)
        for z in (fixture / "releases").rglob("*.zip"):
            shutil.copy2(z, live)
        examples = Path(__file__).resolve().parents[3] / "sdk/native/examples"
        for library, slug in zip(libraries, ("actor-inspector", "script-activity", "spell-discount")):
            with zipfile.ZipFile(live / f"{slug}-1.0.zip", "w") as z:
                z.write(examples / slug / "mod.ini", "mod.ini")
                z.write(library, Path(library).name)
            if slug == "actor-inspector":
                with zipfile.ZipFile(live / f"{slug}-1.1.zip", "w") as z:
                    z.writestr("mod.ini", (examples / slug / "mod.ini").read_text().replace("version = 1.0", "version = 1.1"))
                    z.write(library, Path(library).name)
        with zipfile.ZipFile(live / "strength-capacity-0.9.zip") as original:
            with zipfile.ZipFile(live / "broken.zip", "w") as bad:
                bad.writestr("mod.ini", original.read("mod.ini"))
                bad.writestr("res/main.luau", "error('failed candidate')")
        for name, dependency in (("first.dep", "requires = second.dep@1.0"), ("second.dep", "")):
            with zipfile.ZipFile(live / (name + ".zip"), "w") as z:
                z.writestr("mod.ini", f"id = {name}\nversion = 1.0\ntype = assets\n{dependency}\n")
        subprocess.run([live_host, "live-catalog"], cwd=live, check=True)

        def expect_active(version):
            result = subprocess.run([exe], cwd=stage, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            if result.returncode or "duplicate id" in result.stdout or f"{stable['id']}: active {version}" not in result.stdout:
                raise AssertionError(result.stdout)

        expect_active(stable["version"])
        manual = stage / "native-mods" / "manually-named"
        manual.mkdir(parents=True, exist_ok=True)
        manual_manifest = manifest.replace("version = 1.0", "version = 8.0")
        (manual / "mod.ini").write_text(manual_manifest)
        expect_active(stable["version"])
        receipt = json.loads((stage / "mod-catalog/state.json").read_bytes())["installed"][stable["id"]]
        managed = stage / "mod-catalog/packages" / receipt["folder"]
        (managed / "mod.ini").unlink()
        expect_active("8.0")
        if (manual / "mod.ini").read_text() != manual_manifest:
            raise AssertionError("Manual installation changed")
        print("Managed package discovered alongside intact manual copy")


if __name__ == "__main__":
    main(*sys.argv[1:])
