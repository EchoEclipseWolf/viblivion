"""Prepare a GitHub Pages index, author feeds, and reproducible release ZIPs."""
import argparse
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import re
import shutil
import zipfile

ROOT = Path(__file__).resolve().parents[1]
EXAMPLES = ROOT / "sdk/luau/examples"
DEFAULT_REPO = "EchoEclipseWolf/viblivion-mods"


def save_json(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")


def package(out, slug, preview=False):
    folder = EXAMPLES / slug
    manifest = dict(line.split(" = ", 1) for line in (folder / "mod.ini").read_text().splitlines() if " = " in line)
    version = "0.9" if preview else manifest["version"]
    tag = "browser-preview" if preview else "browser-stable"
    filename = f"{slug}-{version}.zip"
    dest = out / "releases" / tag / filename
    dest.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(dest, "w") as archive:
        for file in sorted(f for f in folder.rglob("*") if f.is_file()):
            data = file.read_bytes()
            if preview and file.name == "mod.ini":
                data = data.replace(b"version = 1.0", b"version = 0.9")
            if preview and file.name == "main.luau":
                data = data.replace(b'label = "Strength multiplier"', b'label = "Strength multiplier (preview)"')
            item = zipfile.ZipInfo(file.relative_to(folder).as_posix(), (2026, 1, 1, 0, 0, 0))
            item.external_attr = 0o100644 << 16
            archive.writestr(item, data, compress_type=zipfile.ZIP_DEFLATED)
    data = dest.read_bytes()
    return {"id": manifest["id"], "name": manifest["name"], "version": version, "author": manifest["author"],
            "summary": manifest["description"], "description": manifest["description"],
            "updated": datetime.now(timezone.utc).date().isoformat(), "published": datetime.now(timezone.utc).date().isoformat(),
            "category": "Gameplay" if slug in ("strength-capacity", "spell-discount") else "Utility",
            "files": {"any": {"tag": tag, "asset": filename, "bytes": len(data), "sha256": hashlib.sha256(data).hexdigest()}}}


def generate(out, repo=DEFAULT_REPO, strength_banner=None, grid_banner=None):
    if not re.fullmatch(r"[\w-]+/[\w.-]+", repo, re.ASCII):
        raise ValueError("Use a GitHub owner/repository name")
    stable = package(out, "strength-capacity")
    grid = package(out, "path-grid-viewer")
    spell = package(out, "spell-discount")
    profiler = package(out, "script-activity")
    inspector = package(out, "actor-inspector")
    probe = package(out, "path-edge-probe")
    dev = package(out, "strength-capacity", True)
    stable["description"] += "\n\nOpen the Mods tab and choose Strength Carry Capacity to adjust the multiplier. The default is 10×."
    dev["description"] += "\n\nThis preview adds a visibly labeled Strength multiplier (preview) control. Its lower version exercises the explicit source override."
    for branch in ("main", "dev"):
        art = out / branch / "art"
        art.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(EXAMPLES / "strength-capacity/icon.png", art / "strength.png")
        for source, name in [(strength_banner, "strength-banner.png"), (grid_banner, "grid-banner.png")]:
            if source:
                shutil.copyfile(source, art / name)
    stable["icon"] = dev["icon"] = "art/strength.png"
    shutil.copyfile(EXAMPLES / "spell-discount/icon.png", out / "main/art/spell-discount.png")
    spell["icon"] = "art/spell-discount.png"
    if strength_banner:
        stable["banner"] = dev["banner"] = "art/strength-banner.png"
    if grid_banner:
        grid["banner"] = probe["banner"] = "art/grid-banner.png"
    weather = [package(out, name) for name in ("world-snow", "world-snow-blizzard", "world-rain", "fire-meteors")]
    for effect in weather:
        effect["category"] = "Visual"
    community = [stable, grid, inspector, profiler, spell, *weather]
    save_json(out / "main/catalog.json", {"schema": 1, "sources": [{"repo": repo, "ref": "main", "ids": [mod["id"] for mod in community]}]})
    save_json(out / "main/mod-source.json", {"schema": 1, "mods": community})
    save_json(out / "dev/mod-source.json", {"schema": 1, "mods": [dev, probe]})
    return stable, grid, dev, probe


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--repo", default=DEFAULT_REPO)
    parser.add_argument("--strength-banner", type=Path)
    parser.add_argument("--grid-banner", type=Path)
    args = parser.parse_args()
    generate(args.output, args.repo, args.strength_banner, args.grid_banner)
