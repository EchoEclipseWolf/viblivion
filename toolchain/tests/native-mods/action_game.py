"""Check gameplay hooks in a disposable Windows QA game with the F11 Smoke save.
Usage: action_game.py <qa game> <built Oblivion.exe> <new staging directory>
"""
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from asset_game import prepare, set_key

game, binary, stage = (Path(arg).resolve() for arg in sys.argv[1:])
pack = prepare(game, stage)
shutil.copy2(binary, stage / "Oblivion.exe")
shutil.copy2(game / "Plugins.txt", stage)
(pack / "mod.ini").write_text("id=test.actions\nversion=1.0\nruntime=viblivion.luau@1.0\n"
                              "requires_service=viblivion.actions@1.0\nrequires_service=viblivion.actors@1.0\nrequires_service=viblivion.actor-details@1.0\n")
(pack / "res").mkdir()
(pack / "res/main.luau").write_text("""
local on = require("viblivion.actions").on
local log = require("viblivion.host").log
-- Keep synchronous diagnostic file writes outside the gameplay callback budget.
local pending = {}
local function mark(message) table.insert(pending, message) end
local actors = require("viblivion.actors")
local inspect = require("viblivion.actor-details").inspect
local magickaBefore
local sawFire, tookStack = false, false
local ward, vetoes, picked, consumed = 0, 0, 0, 0
on("BeforeDamage", function(e)
    if e.spellId == 0x5d501 and e.selfIsPlayer then
        assert(e.effectId ~= 0 and e.baseAmount > 0)
        if not sawFire then mark("fire damage identified and vetoed") sawFire=true end
        return {cancel=true}
    end
    if e.baseAmount == 1000 and e.selfId ~= 0x14 then
        ward = e.selfId
        return {amount=900}
    end
end)
on("OnDamage", function(e)
    if e.selfId == ward and e.amount == 900 then return {amount=800} end
end)
on("AfterDamage", function(e)
    if e.selfId == ward and e.amount == 800 then mark("accepted damage chain") end
end)
on("BeforeDeath", function(e)
    if e.selfId == ward and ward ~= 0 then
        vetoes += 1
        return {cancel=true, health=100}
    end
end)
on("AfterDeath", function(e)
    assert(e.selfId ~= ward)
    mark("unprotected death committed")
end)
on("BeforePickup", function(e)
    if e.itemId == 0xA and e.originName == "takeAll" then
        local cancel = not tookStack
        tookStack = true
        return {cancel=cancel}
    end
    if e.itemId == 0xA and e.selfIsPlayer then
        picked += 1
        return {cancel=picked==1}
    end
end)
on("AfterPickup", function(e)
    if e.itemId == 0xA and e.originName == "takeAll" then assert(e.count==3) mark("bulk loot committed") return end
    if e.itemId == 0xA and e.selfIsPlayer then assert(picked==2) mark("second ground pickup committed") end
end)
on("BeforeConsume", function(e)
    if e.itemId == 0x9310 and e.selfIsPlayer then
        consumed += 1
        return {cancel=consumed==1, amount=2}
    end
end)
on("AfterConsume", function(e)
    if e.itemId==0x9310 and e.selfIsPlayer then assert(consumed==2 and e.amount==2) mark("second potion committed") end
end)
on("OnSpellCostCalculation", function(e)
    if e.spellId==0x5d501 then return {amount=0} end
    if e.spellId==0x27442 and e.selfIsPlayer then return {amount=8} end
end)
on("BeforeCast", function(e)
    if e.spellId==0x27442 and e.selfIsPlayer then
        assert(e.amount==8 and e.skillValue>=0 and e.targetId==0x14)
        magickaBefore = inspect(e.selfId).magicka
        return {amount=3}
    end
end)
on("AfterCast", function(e)
    if e.spellId==0x27442 and e.selfIsPlayer then
        assert(e.amount==3 and math.abs(magickaBefore-inspect(e.selfId).magicka-3)<0.01)
        mark("self cast committed")
    end
end)
return {onFrame=function()
    if vetoes==2 then
        local a = actors.read(ward)
        if a and a.health==100 then mark("lethal damage and direct kill vetoed at 100 health") vetoes=3 end
    end
    for _, message in pending do log(message) end
    table.clear(pending)
end}
""")
(stage / "action-check.txt").write_text("""scn CheckGameplayActions
ref ward
ref mortal
ref ground
begin gamemode
let ward := player.PlaceAtMe 00025314 1 80 0
ward.ModAV Health -1000
ward.Kill
let mortal := player.PlaceAtMe 00025314 1 160 0
mortal.Kill
let ground := player.PlaceAtMe 0000000A 1 30 0
ground.Activate player
ground.Activate player
ward.AddItem 0000000A 3
ward.RemoveAllItems player
ward.RemoveAllItems player
player.AddItem 00009310 2
player.EquipItem 00009310
player.EquipItem 00009310
player.SetAV Destruction 100
player.Cast 00027442 player
end
""")
ini = (game / "Oblivion.ini").read_bytes().decode("latin1")
for key, value in {
    "sHarnessLoadSave": "F11 Smoke", "sHarnessConsole": "2:RunScriptFile action-check.txt",
    "sHarnessPadScript": "wait:5;con:player.cast 0005d501 player;wait:8;quit", "sHarnessShots": "", "bUseMyGamesDirectory": "0",
    "sLocalSavePath": "Saves\\", "bHarnessAlwaysActive": "1", "bHarnessConsoleLog": "1",
    "fHarnessQuitAfter": "35",
}.items():
    ini = set_key(ini, "General", key, value)
(stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = subprocess.SW_HIDE
def run_game():
    subprocess.run([stage / "Oblivion.exe"], cwd=stage, startupinfo=startup,
                   env=dict(os.environ, TES4_ALLOW_MULTI="1"), timeout=150, check=True)


run_game()
log = (stage / "obse.log").read_text(errors="replace")
for marker in ["accepted damage chain", "lethal damage and direct kill vetoed at 100 health",
               "unprotected death committed", "second ground pickup committed", "second potion committed",
               "self cast committed", "fire damage identified and vetoed", "bulk loot committed"]:
    assert "test.actions: " + marker in log, (marker, log[-4000:])
assert "disabled a failed gameplay callback" not in log, log[-4000:]
print("Passed damage, direct death veto, normal death, ground pickup, potion and cast checks")

# Rindir sells a placed world reference. His purchase path passes through the
# ground pickup routine after payment, making double dispatch visible here.
(pack / "res/main.luau").write_text("""
local on = require("viblivion.actions").on
local log = require("viblivion.host").log
local attempts, committed = {}, {}
local nested = false
on("BeforePickup", function(e)
    if e.itemId ~= 0x7101C then return end
    if e.originName == "ground" then nested = true return {cancel=true} end
    if e.originName == "buy" or e.originName == "sell" then
        local kind = e.originName
        attempts[kind] = (attempts[kind] or 0) + 1
        return {cancel=attempts[kind] == 1}
    end
end)
on("AfterPickup", function(e)
    if e.itemId == 0x7101C then committed[e.originName] = (committed[e.originName] or 0) + 1 end
end)
return {onFrame=function()
    for _, kind in {"buy", "sell"} do
        if committed[kind] == 1 then
            assert(attempts[kind] == 2 and not nested)
            committed[kind] = 2
            log("verified " .. kind)
        end
    end
end}
""")
hood_row = "cont_background/page_layout/cont_contents/cont_window/cont_pane/cont_list_contents/Green_Robe_Hood"
(stage / "merchant-check.txt").write_text(f"""scn SelectTestHood
begin Function {{}}
ClickMenuButton "{hood_row}" 1008
end
;;
scn MerchantCheck
ref merchant
begin gamemode
let merchant := GetFormFromMod "Oblivion.esm" "0001D15E"
merchant.SetBarterGold 30000
merchant.Activate player 1
end
""")
sample = ["con:player.GetItemCount 0000000F", "con:player.GetItemCount 0007101C"]
transaction = ["con:Call SelectTestHood", "wait:1", 'con:ClickMenuButton "#4" 1001', "wait:1"]
pad = ["wait:2", "con:set gamehour to 12", "con:player.moveto 0001d15e", "wait:3",
       "con:player.removeallitems", "con:player.additem F 10000", "wait:11",
       'con:ClickMenuButton "#8" 1009', "wait:4", *sample,
       *transaction, *sample, *transaction, *sample,
       'con:ClickMenuButton "#42" 1008', "wait:1",
       *transaction, *sample, *transaction, *sample, "quit"]
(stage / "merchant-pad.txt").write_text(";".join(pad))
for key, value in {"sHarnessConsole": "13:RunScriptFile merchant-check.txt",
                   "sHarnessPadScript": "@merchant-pad.txt", "fHarnessQuitAfter": "100"}.items():
    ini = set_key(ini, "General", key, value)
(stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
harness = stage / "Harness.log"
offset = harness.stat().st_size
run_game()
log = (stage / "obse.log").read_text(errors="replace")
assert all("test.actions: verified " + kind in log for kind in ("buy", "sell")), log[-2000:]
assert "disabled a failed gameplay callback" not in log, log[-2000:]
trace = harness.read_bytes()[offset:].decode(errors="replace")
counts = re.findall(r"con: GetItemCount >> ([\d.]+)\r?\n[^\n]*pad con: player.GetItemCount (0000000F|0007101C)", trace)
gold = [int(float(value)) for value, item in counts if item == "0000000F"]
hoods = [int(float(value)) for value, item in counts if item == "0007101C"]
assert hoods == [0, 0, 1, 1, 0], (hoods, gold)
assert len(gold) == 5 and gold[0] == gold[1] > gold[2] == gold[3] < gold[4], gold
print(f"Passed vendor purchase and sale. Gold {gold}, hood count {hoods}")
