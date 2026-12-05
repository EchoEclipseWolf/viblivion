"""Exercise the real dispatcher with 50 independent C++ packages and 50 isolated Luau VMs."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

with tempfile.TemporaryDirectory() as tmp:
    stage = Path(tmp)
    exe = shutil.copy2(sys.argv[1], stage)
    dll = Path(sys.argv[2])
    platform = "windows-x64.dll" if sys.platform == "win32" else (
        ("macos-" if sys.platform == "darwin" else "linux-") +
        ("arm64" if __import__("platform").machine().lower() in ("aarch64", "arm64") else "x64") + dll.suffix)
    for i in range(100):
        pack = stage / "native-mods" / f"query-{i:03d}"
        pack.mkdir(parents=True)
        manifest = f"id=query-{i:03d}\nversion=1.0\nrequires_service=viblivion.actors@1.1\nrequires_service=viblivion.world@1.0\n"
        if i % 2:
            manifest += "runtime=viblivion.luau@1.0\n"
            (pack / "res").mkdir()
            (pack / "res/main.luau").write_text("""
local actors = require("viblivion.actors")
local host = require("viblivion.host")
local world = require("viblivion.world")
local previous
local lastActorZ, lastEnemyZ = 0, 0
local calls = 0
return {onFrame = function()
    local view = assert(actors.query("MiddleHigh", {kind="NPC", cellId=21}))
    assert(#view > 0 and view:id(1) > 0)
    local id, base, cell, level, kind, _, _, actorZ = view:get(1)
    assert(id == view:id(1) and cell == 21 and kind == "NPC" and level == "High")
    local enemies = assert(world.nearby(11, {kind="Enemy"}))
    assert(#enemies == 1 and enemies:id(1) == 3)
    local _, _, _, _, _, _, _, enemyZ = enemies:get(1)
    assert(actorZ > lastActorZ and enemyZ ~= lastEnemyZ)
    lastActorZ, lastEnemyZ = actorZ, enemyZ
    local items = assert(world.nearby(11, {type="WEAP"}))
    assert(#items == 1 and items:id(1) == 4)
    if calls == 1 then
        assert(not pcall(function() return previous:id(1) end))
        assert(not pcall(view.id, {}, 1))
    end
    previous = view
    calls += 1
    if calls == 240 then host.log("Luau frame verified") end
end}
""")
        else:
            shutil.copy2(dll, pack / platform)
            (pack / "config.ini").write_text("[test]\nfixture=1\n")
        (pack / "mod.ini").write_text(manifest)
    result = subprocess.run([exe, "query-packages"], cwd=stage, text=True, stdout=subprocess.PIPE)
    if result.returncode:
        sys.exit(f"query-packages exited {result.returncode}\n{result.stdout}")
    assert result.stdout.count("native frame verified") == 50, result.stdout
    assert result.stdout.count("Luau frame verified") == 50, result.stdout
    print(result.stdout.splitlines()[-1])
