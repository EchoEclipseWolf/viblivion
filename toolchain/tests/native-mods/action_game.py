"""Check gameplay hooks in a disposable Windows QA game with the F11 Smoke save.
Usage: action_game.py <qa game> <built Oblivion.exe> <new staging directory>
"""
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from asset_game import fixture_esp, prepare, set_key

game, binary, stage = (Path(arg).resolve() for arg in sys.argv[1:])
pack = prepare(game, stage)
shutil.copy2(binary, stage / "Oblivion.exe")
def field(tag, data):
    return struct.pack("<4sH", tag, len(data)) + data


def record(tag, form, body):
    return struct.pack("<4sIIII", tag, len(body), 0, form, 0) + body


def install_probe_esp(data):
    # Create an armor form at local ID 800 and give Heal Minor Wounds two independent effects.
    armor = bytearray(fixture_esp(data / "Oblivion.esm", "IconGold.dds"))
    header = armor.index(b"ARMO", armor.index(b"GRUP") + 12)
    struct.pack_into("<I", armor, header + 12, 0x01000800)
    struct.pack_into("<I", armor, armor.index(b"HEDR") + 10, 4)
    body = field(b"EDID", b"StandardRestoreHealth1Novice\0") + field(b"FULL", b"Heal Minor Wounds\0")
    body += field(b"SPIT", struct.pack("<IIIB3x", 0, 11, 0, 1))
    for code, actor_value in ((b"REHE", 8), (b"REFA", 10)):
        body += field(b"EFID", code) + field(b"EFIT", struct.pack("<4sIIIII", code, 8, 0, 0, 0, actor_value))
    spell = record(b"SPEL", 0x27442, body)
    group = struct.pack("<4sI4sII", b"GRUP", 20 + len(spell), b"SPEL", 0, 0)
    (data / "AssetPriorityFixture.esp").write_bytes(armor + group + spell)


install_probe_esp(stage / "Data")
plugins = (game / "Plugins.txt").read_text().splitlines()
if "AssetPriorityFixture.esp" not in plugins:
    plugins.append("AssetPriorityFixture.esp")
(stage / "Plugins.txt").write_text("\n".join(plugins) + "\n")
(pack / "mod.ini").write_text("id=test.actions\nversion=1.0\nruntime=viblivion.luau@1.0\n"
                              "requires_service=viblivion.actions@1.1\nrequires_service=viblivion.records@1.0\nrequires_service=viblivion.actors@1.0\nrequires_service=viblivion.actor-details@1.0\n")
(pack / "res").mkdir()
(pack / "res/main.luau").write_text("""
local on = require("viblivion.actions").on
local log = require("viblivion.host").log
-- Keep synchronous diagnostic file writes outside the gameplay callback budget.
local pending = {}
local function mark(message) table.insert(pending, message) end
local actors = require("viblivion.actors")
local inspect = require("viblivion.actor-details").inspect
local records = require("viblivion.records")
local host = require("viblivion.host")
local gear, recordStep, original, observed = {}, 0, nil, {}
local function once(key)
    if not observed[key] then observed[key] = true mark(key) end
end
on("OnCarryCapacityCalculation", function(e)
    if e.selfIsPlayer and e.skillValue > 0 then once("capacity calculated") return {amount=e.amount*2} end
end)
on("OnSkillUseGain", function(e)
    if e.selfIsPlayer and e.baseAmount > 0 then once("skill use calculated") return {amount=0} end
end)
on("OnFatigueRecovery", function(e)
    if e.selfIsPlayer and e.baseAmount > 0 then once("fatigue rate calculated") return {amount=1} end
end)
on("BeforeEffect", function(e)
    if e.selfIsPlayer and e.spellId==0x27442 and e.targetId==0x14 then
        if e.effectId==0x41464552 then return {cancel=true} end
        assert(e.effectId==0x45484552)
        once("effect identified") return {amount=7,duration=2}
    end
end)
on("OnEffect", function(e)
    if e.selfIsPlayer and e.spellId==0x27442 and e.targetId==0x14 then
        assert(e.resistance==1 and e.effectId==0x45484552)
        return {amount=11,duration=3}
    end
end)
on("AfterEffect", function(e)
    if e.selfIsPlayer and e.spellId==0x27442 and e.outcome=="applied" then
        assert(e.effectId==0x45484552 and e.amount==11 and e.duration==3) once("edited effect applied")
    elseif e.spellId==0x27442 and e.effectId==0x41464552 and e.outcome=="canceled" then
        once("sibling effect vetoed")
    end
end)
for _, name in {"Equip","Unequip"} do
    on("Before"..name, function(e)
        if e.selfIsPlayer and e.itemId==0x7101C then
            gear[name]=(gear[name] or 0)+1
            return {cancel=gear[name]==1}
        end
    end)
    on("After"..name, function(e)
        if e.selfIsPlayer and e.itemId==0x7101C then
            assert(gear[name]==2 and e.hasInstance and e.instanceId~=0)
            if name=="Equip" then gear.token=e.instanceId else assert(e.instanceId==gear.token) end
            once(name.." committed after veto")
        end
    end)
end
local probeWeapon, weaponDamage, potionGold
local function checkRecords()
    if recordStep==3 then return end
    local form = host.lookupForm("AssetPriorityFixture.esp",0x800)
    if not form then return end
    local rec = records.read(form.id)
    assert(rec.type=="ARMO")
    if recordStep==0 then
        assert(table.find(records.list("ARMO"), form.id))
        assert(records.read(0x27442).spellCost==11)
        potionGold = records.read(0x9310).value
        assert(potionGold ~= nil and records.set(0x9310,"value",39))
        probeWeapon = records.list("WEAP")[1]
        weaponDamage = records.read(probeWeapon).weaponDamage
        assert(records.set(probeWeapon,"weaponDamage",67) and records.set(0x27442,"spellCost",17))
        original = rec.weight
        assert(records.set(form.id,"weight",72.5) and records.set(form.id,"value",143))
    elseif recordStep==1 then
        assert(records.read(0x9310).value==39 and records.clear(0x9310,"value"))
        assert(records.read(probeWeapon).weaponDamage==67 and records.read(0x27442).spellCost==17)
        assert(records.clear(probeWeapon,"weaponDamage") and records.clear(0x27442,"spellCost"))
        assert(rec.weight==72.5 and rec.value==143)
        assert(records.clear(form.id,"weight"))
    else
        assert(records.read(0x9310).value==potionGold)
        assert(records.read(probeWeapon).weaponDamage==weaponDamage and records.read(0x27442).spellCost==11)
        assert(rec.weight==original and rec.value==143)
        once("loaded ESP record edited and restored")
    end
    recordStep+=1
end
local magickaBefore, healthBefore
local sawFire, tookStack = false, false
local ward, vetoes, picked, consumed = 0, 0, 0, 0
on("BeforeDamage", function(e)
    if e.spellId == 0x5d501 and e.selfIsPlayer then
        assert(e.effectId ~= 0 and e.baseAmount > 0)
        if not sawFire then mark("fire damage identified and vetoed") sawFire=true end
        return {cancel=true}
    end
    -- Keep combat damage from unrelated actors out of the timed healing measurement.
    if healthBefore and e.selfIsPlayer then return {cancel=true} end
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
        healthBefore = actors.read(e.selfId).health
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
    checkRecords()
    if healthBefore and sawFire then
        local gain = actors.read(0x14).health - healthBefore
        if not observed.healSample then mark("Healing sample "..healthBefore.." + "..gain) observed.healSample=true end
        if gain >= 32 then
            assert(gain < 35, "unexpected total healing "..tostring(gain))
            mark("timed healing committed")
            healthBefore = nil
        end
    end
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
ward.RemoveItem 0000000A 32767
ward.AddItem 0000000A 3
ward.RemoveAllItems player
ward.RemoveAllItems player
player.AddItem 00009310 2
player.EquipItem 00009310
player.EquipItem 00009310
player.AddItem 0007101C 1
player.EquipItem 0007101C
player.EquipItem 0007101C
player.UnequipItem 0007101C
player.UnequipItem 0007101C
IncrementPlayerSkillUse block 0 1
player.ModAV Fatigue -80
player.SetAV Destruction 100
end
""")
ini = (game / "Oblivion.ini").read_bytes().decode("latin1")
for key, value in {
    "sHarnessLoadSave": "F11 Smoke", "sHarnessConsole": "2:RunScriptFile action-check.txt",
    "sHarnessPadScript": ("wait:4;con:player.SetAVMod Health damage -50;con:player.cast 00027442 player;"
                         "wait:8;con:player.cast 0005d501 player;wait:5;quit"), "sHarnessShots": "", "bUseMyGamesDirectory": "0",
    "sLocalSavePath": "Saves\\", "bHarnessAlwaysActive": "1", "bHarnessConsoleLog": "1",
    "fHarnessQuitAfter": "45",
}.items():
    ini = set_key(ini, "General", key, value)
(stage / "Oblivion.ini").write_bytes(ini.encode("latin1"))
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = subprocess.SW_HIDE
def run_game():
    subprocess.run([stage / "Oblivion.exe"], cwd=stage, startupinfo=startup,
                   env=dict(os.environ, VIBLIVION_ALLOW_MULTI="1"), timeout=150, check=True)


run_game()
log = (stage / "obse.log").read_text(errors="replace")
for marker in ["accepted damage chain", "lethal damage and direct kill vetoed at 100 health",
               "unprotected death committed", "second ground pickup committed", "second potion committed",
               "self cast committed", "fire damage identified and vetoed", "bulk loot committed",
               "capacity calculated", "skill use calculated", "fatigue rate calculated", "effect identified",
               "edited effect applied", "sibling effect vetoed", "timed healing committed", "Equip committed after veto", "Unequip committed after veto",
               "loaded ESP record edited and restored"]:
    assert "test.actions: " + marker in log, (marker, log[-4000:])
assert "disabled a failed gameplay callback" not in log, log[-4000:]
print("Passed actor calculations, per-effect edits and veto, equipment stack identity, loaded record overlays and gameplay actions")

# Rindir sells a placed world reference. His purchase path passes through the
# ground pickup routine after payment, making double dispatch visible here.
(pack / "res/main.luau").write_text("""
local on = require("viblivion.actions").on
local log = require("viblivion.host").log
local attempts, committed = {}, {}
local nested = false
on("OnBarterPriceCalculation", function(e)
    if e.itemId==0x7101C then
        assert(e.selfIsPlayer and e.targetId==0x1d15e)
        return {amount=if e.originName=="buy" then 37 else 11}
    end
end)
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
assert gold == [10000, 10000, 9963, 9963, 9974], gold
print(f"Passed vendor purchase and sale. Gold {gold}, hood count {hoods}")
