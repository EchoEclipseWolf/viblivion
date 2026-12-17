"""Exercise the shipped weather effects through the real host, VMs and F11 lifecycle."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

examples = Path(__file__).resolve().parents[3] / "sdk/luau/examples"
with tempfile.TemporaryDirectory() as tmp:
    stage = Path(tmp)
    exe = shutil.copy2(sys.argv[1], stage)
    for name in ("world-snow", "world-snow-blizzard", "world-rain", "fire-meteors"):
        shutil.copytree(examples / name, stage / "native-mods" / name)
    for name, source in {
        "test.emitter": """
local effects = require("viblivion.effects")
return {onFrame = function()
    assert(effects.winner("test.emitter:embers") == "test.consumer")
    assert(effects.emit("embers", vector.create(1,2,3), 7, 0.05, 0.4))
end}
""",
        "test.consumer": """
local effects = require("viblivion.effects")
local particles = require("viblivion.scene-particles")
assert(effects.register("test.emitter:embers", 5, "replace", function(f)
    assert(f.slot == "test.emitter:embers" and f.worldId == 7 and f.anchor.x == 1 and f.wind == nil)
    assert(particles.sprite("textures/embers.dds", f.anchor, 4, 0xffffff, f.intensity))
end))
return {}
""",
    }.items():
        mod = stage / "native-mods" / name
        (mod / "res").mkdir(parents=True)
        (mod / "mod.ini").write_text(f"id={name}\nversion=1.0\nruntime=viblivion.luau@1.0\nsuspend=unload\n"
                                     "requires_service=viblivion.effects@1.0\nrequires_service=viblivion.scene-particles@1.0\n")
        (mod / "res/main.luau").write_text(source)
    (stage / "native-mods/preferences.ini").write_text("[test.emitter]\nenabled=0\n")
    subprocess.run([exe, "weather-effects"], cwd=stage, check=True, timeout=45)
