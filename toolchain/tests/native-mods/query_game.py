"""Windows retail-data regression. Arguments: QA game, built actor_query_probe DLL, new output folder."""
from pathlib import Path
import os
import re
import shutil
import subprocess
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
from asset_game import prepare, set_key

game, dll, stage = (Path(arg).resolve() for arg in sys.argv[1:])
pack = prepare(game, stage)
(stage / "Plugins.txt").write_bytes((game / "Plugins.txt").read_bytes())
imports = "version=1.0\nrequires_service=viblivion.actors@1.1\nrequires_service=viblivion.world@1.0\n"
(pack / "mod.ini").write_text("id=a.probe\n" + imports)
shutil.copy2(dll, pack / "windows-x64.dll")
script = stage / "native-mods/script"
(script / "res").mkdir(parents=True)
(script / "mod.ini").write_text("id=b.inspect\nruntime=viblivion.luau@1.0\n" + imports)
(script / "res/main.luau").write_text("""
local world = require("viblivion.world")
local actors = require("viblivion.actors")
local host = require("viblivion.host")
local done = false
return {onFrame=function()
    if done then return end
    local locks = assert(world.nearby(400, {type="MISC",baseId=10}))
    if #locks == 0 then return end
    local a, base, _, level, kind, x,y,z, sig = locks:get(1)
    assert(base == 10 and sig == "MISC" and kind == "Object" and level == "None")
    local center = assert(world.nearby(11, {centerId=a}))
    for i=1,#center do
        local id,_,_,_,_,px,py,pz = center:get(i)
        assert(id ~= a and (px-x)^2+(py-y)^2+(pz-z)^2 <= 121.0001)
    end
    local high = assert(actors.query("MiddleHigh"))
    for i=1,#high do
        local _,_,_,tier,k = high:get(i)
        assert(tier == "High" or tier == "MiddleHigh")
        assert(k == "NPC" or k == "Creature")
    end
    local enemies = assert(world.nearby(512, {kind="Enemy", type="CREA", baseId=0x25314}))
    if #enemies == 0 then return end
    local rat = enemies:id(1)
    local activeCreatures = assert(actors.query("MiddleHigh", {kind="Creature",baseId=0x25314}))
    local found = false
    for i=1,#activeCreatures do
        if activeCreatures:id(i) == rat then found = true end
    end
    assert(found)
    host.log("spawned hostile rat matched enemy and active creature queries")
    host.log("live placed lockpick and process queries passed")
    done=true
end}
""")
(stage / "spawn-enemy.txt").write_text(
    "scn SpawnEnemy\nref enemy\nbegin gamemode\nlet enemy := player.PlaceAtMe 00025314 1 80 0\n"
    "enemy.StartCombat player\nend\n")
ini = (game / "Oblivion.ini").read_bytes().decode("latin1")
for key,val in {"sHarnessPadScript":"wait:1;con:player.placeatme 0000000a 1 100 0;wait:7;quit",
                "sHarnessLoadSave":"F11 Smoke","sHarnessConsole":"2:RunScriptFile spawn-enemy.txt","sHarnessShots":"",
                "bUseMyGamesDirectory":"0","sLocalSavePath":"Saves\\","bHarnessAlwaysActive":"1",
                "bHarnessConsoleLog":"1","fHarnessQuitAfter":"30"}.items():
    ini=set_key(ini,"General",key,val)
(stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = subprocess.SW_HIDE
subprocess.run([stage/"Oblivion.exe"], cwd=stage, startupinfo=startup, env=dict(os.environ,VIBLIVION_ALLOW_MULTI="1"),timeout=100,check=True)
log = (stage/"obse.log").read_text(errors="replace")
assert "spawned hostile rat matched" in log, log[-3000:]
assert "live placed lockpick and process queries passed" in log, log[-3000:]
timing = re.search(r"world p95 us: actors ([\d.]+) spatial ([\d.]+) cached100 ([\d.]+)", log)
assert timing, log[-3000:]
assert float(timing[3]) < 500, f"100 shared nearby lookups exceeded 0.5 ms p95: {timing[0]}"
print("\n".join(line for line in log.splitlines() if "world p95" in line or "live placed" in line or "spawned hostile" in line))
