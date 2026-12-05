"""Real C ABI and Luau packages exercise ordered hooks and reversible overrides."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

probe, dll = map(Path, sys.argv[1:3])
with tempfile.TemporaryDirectory() as tmp:
    stage = Path(tmp)
    exe = shutil.copy2(probe, stage)
    root = stage / "native-mods"
    imports = "requires_service=viblivion.actions@1.1\nrequires_service=viblivion.records@1.0\n"
    base = root / "native"
    base.mkdir(parents=True)
    (base / "mod.ini").write_text("id=base\nversion=1.0\nlive=modifiers\n" + imports)
    shutil.copy2(dll, base / sys.argv[3])
    mod = root / "script"
    (mod / "res").mkdir(parents=True)
    (mod / "mod.ini").write_text("id=second\nversion=1.0\nlive=modifiers\nruntime=viblivion.luau@1.0\nrequires=base@1.0\n" + imports)
    (mod / "res/main.luau").write_text("""
local r = require("viblivion.records")
local on = require("viblivion.actions").on
local ids = r.list("WEAP")
assert(#ids == 1 and ids[1] == 42 and r.read(42).type == "WEAP")
assert(r.set(42,"weight",3) and r.set(42,"weaponDamage",32) and r.set(43,"spellCost",7))
assert(not r.set(42,"spellCost",1) and not r.set(43,"weaponDamage",1))
assert(not r.set(42,"weaponDamage",65536) and not r.set(42,"value",1.7))
assert(r.set(42,"value",50) and r.clear(42,"value") and not r.clear(42,"value"))
on("OnCarryCapacityCalculation",function(e) return {amount=e.amount+25} end)
on("OnSkillUseGain",function(e) return {amount=e.amount*3} end)
on("OnFatigueRecovery",function(e) return {amount=e.amount+4} end)
on("OnBarterPriceCalculation",function(e) return {amount=if e.originName=="buy" then 7 else 3} end)
on("BeforeEffect",function(e) return {amount=e.amount+3,duration=e.duration*2} end)
on("OnEffect",function(e) return {amount=e.amount+1,duration=e.duration+1} end)
on("AfterEffect",function(e) assert(e.outcome=="applied" and e.duration==5) return {amount=999} end)
on("BeforeEquip",function(e) return {cancel=e.itemId==99} end)
on("BeforeUnequip",function(e) return {cancel=e.itemId==99} end)
return {}
""")
    subprocess.run([exe, "editable"], cwd=stage, check=True, timeout=60)
