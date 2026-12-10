"""Verify Av Latta Magicka's released forms and scripts in a staged game."""
import argparse
import re
from pathlib import Path
from tempfile import TemporaryDirectory
from uuid import uuid4

from test_game import run_game
from test_menuque import query_file


def check_av_latta(stage, ini, name="av-latta"):
    declarations = "ref spell\nref token\nref checkInstall\nfloat before\nlong code\nstring_var icon"
    probe = '''set value to IsPluginInstalled "OBME"
PrintToConsole "OBME-loaded %.0f" value
set value to GetPluginVersion "OBSE_Kyoma_MenuQue"
PrintToConsole "MenuQue-version %.0f" value
set value to IsPluginInstalled "AddActorValues"
PrintToConsole "AAV-loaded %.0f" value
set checkInstall to GetFormFromMod "Av Latta Magicka.esm" "01B767"
let value := Call checkInstall
PrintToConsole "ALM-install-check %.0f" value
set spell to GetFormFromMod "Av Latta Magicka.esm" "05CE53"
set value to GetNthEIBaseCost spell 0
PrintToConsole "Longstride-cost-A %.2f" value
set value to GetNthEIBaseCost spell 1
PrintToConsole "Longstride-cost-B %.2f" value
SetNthEIIconPath "AvLattaMagicka\\effects\\destruction\\damage_health.dds" spell 0
let icon := GetNthEIIconPath spell 0
PrintToConsole "OBME-icon %z" icon
SetNthEIVFXCode 1414550354 spell 0
set value to GetNthEIVFXCode spell 0
PrintToConsole "OBME-visual %.0f" value
ClearNthEIVFXCode spell 0
let value := (GetNthEIVFXCode spell 0) == (GetNthEICode spell 0)
PrintToConsole "OBME-visual-cleared %.0f" value
set spell to GetFormFromMod "Av Latta Magicka.esm" "01430A"
set code to GetNthEICode spell 0
set value to GetMagicEffectHandlerC code
PrintToConsole "RSPT-handler %.0f" value
set token to GetFormFromMod "Av Latta Magicka.esm" "0067D9"
set before to player.GetActorValueCurrentF token
PrintToConsole "RSPT-before %.1f" before
set spell to GetFormFromMod "Av Latta Magicka.esm" "006EB8"
player.AddSpell spell'''
    body = '''set token to GetFormFromMod "Av Latta Magicka.esm" "0067D9"
set value to player.GetActorValueCurrentF token
PrintToConsole "RSPT-current %.1f" value
set value to almQ.fVersion
PrintToConsole "ALM-version %.2f" value'''
    def write_probe(filename, variables, script):
        source = f"scn ALMCheck\n{variables}\nbegin gamemode\n{script}\nend"
        (stage / filename).write_text(source, encoding="ascii")
        return "RunScriptFile " + filename

    read = write_probe("alm-read.txt", "float value\nref token", body)
    run_game(stage, ini, name + "-apply", None, "GuestInput", probe,
             ["OBME-loaded 1", "MenuQue-version 16", "AAV-loaded 1", "ALM-install-check 1",
              "Longstride-cost-A 0.10", "Longstride-cost-B 0.05", "ALM-version 1.26",
              r"OBME-icon AvLattaMagicka\effects\destruction\damage_health.dds", "OBME-visual 1414550354",
              "OBME-visual-cleared 1",
              f"RSPT-handler {int.from_bytes(b'MDAV', 'little')}", "RSPT-before 0.0", "RSPT-current 100.0"],
             declarations=declarations, later_commands=[(8, read), (10, "save ALMActive")], quit_after=12)
    remove = write_probe("alm-remove.txt", "ref spell",
                         'set spell to GetFormFromMod "Av Latta Magicka.esm" "006EB8"\nplayer.RemoveSpell spell')
    cast = write_probe("alm-cast.txt", "ref spell\nref charm\nfloat value", f'''set value to GetMagicEffectHandlerC {int.from_bytes(b"CHRM", "little")}
PrintToConsole "Charm-handler %.0f" value
let charm := GetMEUsedObjectC {int.from_bytes(b"CHRM", "little")}
set value to IsFormValid charm
PrintToConsole "Charm-script %.0f" value
set spell to GetFormFromMod "Av Latta Magicka.esm" "01430A"
player.SetAV Restoration 100
player.SetAV Magicka 1000
player.AddSpell spell
player.Cast spell player''')
    duration = write_probe("alm-duration.txt", "long i\nlong count\nlong code\nfloat value", f'''set count to player.GetAECount
set i to 0
while i < count
 set code to player.GetNthAECode i
 if code == {int.from_bytes(b"RSPT", "little")}
  set value to player.GetNthAEDuration i
  PrintToConsole "RSPT-duration %.2f" value
 endif
 let i += 1
loop''')
    dispel = write_probe("alm-dispel.txt", "ref spell", '''set spell to GetFormFromMod "Oblivion.esm" "08D1E9"
player.SetAV Mysticism 100
SetNthEIMagnitude 1 spell 0
player.AddSpell spell
player.Cast spell player''')
    trace = run_game(stage, ini, name + "-reload", None, "ALMActive", body,
                     ["RSPT-current 100.0", "RSPT-current 0.0", "RSPT-current 40.0", "ALM-version 1.26",
                      f"Charm-handler {int.from_bytes(b'SEFF', 'little')}", "Charm-script 1"],
                     declarations=declarations, later_commands=[(3, remove), (6, read), (7, cast), (11, read),
                                                               (12, duration), (13, dispel), (17, duration)],
                     quit_after=19)
    durations = [float(value) for value in re.findall(r"con: RSPT-duration ([0-9.]+)", trace)]
    if len(durations) != 2 or not (durations[0] == 120 and 0 < durations[1] < durations[0]):
        raise AssertionError(f"Partial Dispel produced unexpected effect durations {durations}")
    print(f"Partial Dispel shortened Petrification Resistance from 120 to {durations[1]} seconds")


def check_reader_isolation(stage, ini, name):
    """Read other files and types after deliberately rejecting one file's globals."""
    with TemporaryDirectory(prefix="isolation-", dir=stage / "native-mods") as root:
        package = Path(root)
        (package / "res").mkdir()
        (package / "mod.ini").write_text(
            "id=test.isolate\nversion=1.0\nruntime=viblivion.luau@1.0\n"
            "esp_reader=probe GLOB SPEL @condition 14:0 277:0\n", encoding="ascii")
        (package / "res/main.luau").write_text("return {}", encoding="ascii")
        (package / "res/probe.luau").write_text("""
local bad = 0
local other, spell, condition = false, false, false
return function(r)
    if r.event == "condition" then
        if not condition and r.name ~= "" then
            condition = true
            log("condition source " .. tostring(r.name))
        end
    elseif r.type == "GLOB" and string.lower(r.filename) == "oblivion.esm" then
        bad += 1
        error("deliberate failure " .. tostring(bad))
    elseif bad >= 3 and r.type == "GLOB" and not other then
        other = true
        log("isolated by file " .. r.filename)
    elseif bad >= 3 and r.type == "SPEL" and not spell then
        spell = true
        log("isolated by type " .. r.filename)
    end
end
""", encoding="ascii")
        check_declared_commands(stage, ini, name)
        log = (stage / (name + "-commands-obse.log")).read_text(errors="replace")
        assert "deliberate failure 3" in log and "deliberate failure 4" not in log
        assert "isolated by type" in log and "isolated by file" in log and "condition source" in log
        print("Verified reader isolation by file and record type and condition source names", flush=True)


def check_declared_commands(stage, ini, name):
    mods = stage / "native-mods"
    with TemporaryDirectory(dir=mods) as good, TemporaryDirectory(dir=mods) as conflict, TemporaryDirectory(dir=mods) as forward:
        for folder, manifest, script in [
            (good, """id=test.commands
esp_reader=read GLOB SPEL
obse_plugin=ProbeMath 7 0x6000-0x6007
obse_command=0x6000 ProbeDouble number x:float alias=ProbeTwice
obse_command=0x6001 ProbeWord string
obse_command=0x6002 ProbeReject number code:effectCode
obse_command=0x6003 ProbeEcho string text:string
obse_command=0x6004 ProbeRef number ref amount:int?=23
obse_command=0x6005 ProbeFormat string text:format
obse_command=0x6006 ProbeMetadata number code:effectCode
obse_command=0x6007 ProbeForms forms npc:npc?
""", """local savedCall
return {onScriptCommand=function(op,args,record)
    if op == 0x6000 then return args.x * 2 end
    if op == 0x6001 then return "registered" end
    if op == 0x6002 then return 7, {["data.example"]=0, unknown=1} end
    if op == 0x6003 then
        if savedCall and savedCall("actor.info", 0x14) ~= nil then return "stale call" end
        return args.text
    end
    if op == 0x6004 then
        savedCall = args.call
        return if args.refId == 0x14 and args.call("actor.info", args.refId) then args.amount else -1
    end
    if op == 0x6005 then return args.text end
    if op == 0x6006 then return record["data.probe"] or 0, {["data.probe"]=73} end
    if op == 0x6007 and not args.npc then return {0x14,{actor=0x14}} end
end}"""),
            (conflict, """id=test.commands-conflict
requires=test.commands@1.0
obse_plugin=ProbeConflict 1 0x6004-0x6007
obse_command=0x6006 ProbeUnpublished number
""", "return {onScriptCommand=function() return 1 end}"),
            (forward, """id=test.forward
requires=test.commands@1.0
esp_reader=overlap SPEL
obse_plugin=ProbeForward 1 0x6008
obse_command=0x6008 ProbeInstalled forward:IsPluginInstalled
""", "return {}"),
        ]:
            package = Path(folder)
            (package / "mod.ini").write_text("version=1.0\nruntime=viblivion.luau@1.0\n" + manifest, encoding="ascii")
            (package / "res").mkdir()
            (package / "res/main.luau").write_text(script, encoding="ascii")
        (Path(good) / "res/read.luau").write_text("""
local sawGlobal = false
return function(r)
    if r.type == "GLOB" and not sawGlobal then
        for _, c in r.chunks do
            if c.tag == "FLTV" and buffer.len(c.data) == 4 then
                log("read a global before form construction")
                sawGlobal = true
                break
            end
        end
    elseif r.type == "SPEL" and r.formId == 0xa9826 then
        for i, c in r.chunks do
            local body = r.chunks[i+1]
            if c.tag == "EFID" and body and body.tag == "EFIT" then
                return {effects={{first=i, last=i+1, code=buffer.readu32(c.data,0), duration=37}}}
            end
        end
    end
end
""", encoding="ascii")
        (Path(forward) / "res/overlap.luau").write_text("""
return function(r)
    if r.formId == 0xa9826 then
        for i, c in r.chunks do
            if c.tag == "EFID" then
                return {effects={{first=i, last=i, code=buffer.readu32(c.data,0), duration=99}}}
            end
        end
    end
end
""", encoding="ascii")
        code = int.from_bytes(b"DSPL", "little")
        run_game(stage, ini, name + "-commands", None, "GuestInput", f'''set value to GetPluginVersion "ProbeMath"
PrintToConsole "Probe-version %.0f" value
set value to IsPluginInstalled "ProbeConflict"
PrintToConsole "Probe-conflict %.0f" value
set value to ProbeInstalled "ProbeMath"
PrintToConsole "Probe-forward %.0f" value
set value to ProbeTwice 3.5
PrintToConsole "Probe-double %.1f" value
let label := ProbeWord
PrintToConsole "Probe-word %z" label
set value to player.ProbeRef
PrintToConsole "Probe-reference %.0f" value
set value to player.ProbeRef 34
PrintToConsole "Probe-supplied %.0f" value
let label := ProbeFormat "value=%.0f" value
PrintToConsole "Probe-format %z" label
let label := ProbeEcho "argument"
PrintToConsole "Probe-echo %z" label
let refs := ProbeForms
let value := ar_Size refs
PrintToConsole "Probe-forms %.0f" value
let refs := mqGetCurrentQuests 5
let value := ar_Size refs
if value > 0
    PrintToConsole "Probe-quests present"
endif
set value to ProbeReject {code}
PrintToConsole "Probe-rejected %.0f" value
set value to GetMagicEffectHandlerC {code}
PrintToConsole "Probe-preserved %.0f" value
set value to SetMagicEffectHandlerIntParamC "DispelPower" {code} 1
PrintToConsole "Probe-param %.0f" value
set value to SetMagicEffectHandlerIntParamC "UnknownKey" {code} 1
PrintToConsole "Probe-unknown-param %.0f" value
SetMagicEffectHostilityC 4 {code}
set value to GetMagicEffectHostilityC {code}
PrintToConsole "Probe-beneficial %.0f" value
SetMagicEffectHostilityC 2 {code}
set value to GetMagicEffectHostilityC {code}
PrintToConsole "Probe-hostile %.0f" value
set value to ProbeMetadata {code}
set value to ProbeMetadata {code}
PrintToConsole "Probe-metadata %.0f" value
set spell to GetFormFromMod "Oblivion.esm" "0A9826"
set value to GetNthEIDuration spell 0
PrintToConsole "Probe-decoded-duration %.0f" value''',
                 ["Probe-version 7", "Probe-conflict 0", "Probe-forward 1", "Probe-double 7.0", "Probe-word registered",
                  "Probe-reference 23", "Probe-supplied 34", "Probe-format value=34",
                  "Probe-forms 2", "Probe-quests present", "Probe-metadata 73",
                  "Probe-echo argument", "Probe-rejected 0", f"Probe-preserved {code}", "Probe-param 1",
                  "Probe-unknown-param 0", "Probe-beneficial 4", "Probe-hostile 2", "Probe-decoded-duration 37"],
                 declarations="string_var label\nref spell\narray_var refs")
        log = (stage / (name + "-commands-obse.log")).read_text(errors="replace")
        assert "test.commands: read a global before form construction" in log
        assert "test.forward: overlapping ESP effect spans" in log


def check_magic_hooks(stage, ini, name):
    """Exercise the public hooks through real casts, including veto after OBME proposes edits."""
    with TemporaryDirectory(prefix="magic-hook-probe-", dir=stage / "native-mods") as folder:
        package = Path(folder)
        (package / "mod.ini").write_text(
            "id=test.magic-hooks\nversion=1.0\nruntime=viblivion.luau@1.0\n"
            "requires=obme@0.3\nrequires_service=viblivion.actions@1.2\n", encoding="ascii")
        (package / "res").mkdir()
        (package / "res/main.luau").write_text("""
local on = require("viblivion.actions").on
local log = require("viblivion.host").log
local phases, pending = {}, {}
local rspt, dispel = 0x54505352, 0x4c505344
local veto = true
local lastQuery
for _, phase in {"BeforeMagicEffect", "OnMagicEffect", "AfterMagicEffect"} do
    on(phase, function(e)
        if e.targetId ~= 0x14 or (e.effectId ~= rspt and e.effectId ~= dispel) then return end
        assert(e.kind == phase and e.effect.effectId == e.effectId)
        if lastQuery then assert(not pcall(lastQuery)) end
        lastQuery = e.activeEffects
        if phase == "BeforeMagicEffect" then
            phases[e.effectId] = "before"
        elseif phase == "OnMagicEffect" then
            assert(phases[e.effectId] == "before")
            phases[e.effectId] = "on"
            if e.effectId == dispel then
                assert(e.handled)
                if veto then veto = false return {cancel=true} end
            end
        else
            assert(phases[e.effectId] == "on")
            phases[e.effectId] = nil
            table.insert(pending, (if e.effectId == rspt then "ordinary " else "replacement ") .. e.outcome)
        end
    end)
end
return {onFrame=function()
    for _, message in pending do log(message) end
    table.clear(pending)
end}
""", encoding="ascii")
        run = name + "-hooks"
        trace = run_game(stage, ini, run, None, "ALMActive", "set value to 1", [],
                         later_commands=[(2, "RunScriptFile alm-remove.txt"), (4, "RunScriptFile alm-cast.txt"),
                                         (8, "RunScriptFile alm-dispel.txt"), (11, "RunScriptFile alm-duration.txt"),
                                         (12, "RunScriptFile alm-dispel.txt"), (16, "RunScriptFile alm-duration.txt")],
                         quit_after=18)
        log = (stage / (run + "-obse.log")).read_text(errors="replace")
        durations = [float(v) for v in re.findall(r"con: RSPT-duration ([0-9.]+)", trace)]
        assert len(durations) == 2 and durations[0] == 120 and 0 < durations[1] < 120, durations
        for marker in ("ordinary applied", "replacement canceled", "replacement applied"):
            assert "test.magic-hooks: " + marker in log, marker
        assert "disabled a failed gameplay callback" not in log
        print("Verified all three magic hooks, ordinary application, later veto and accepted replacement", flush=True)


def check_effect_properties(stage, ini, name):
    """Three stock spells share a one-summon cap in two plugin-defined groups."""
    with TemporaryDirectory(prefix="magic-property-probe-", dir=stage / "native-mods") as folder:
        package = Path(folder)
        (package / "mod.ini").write_text(
            "id=test.effect-properties\nversion=1.0\nruntime=viblivion.luau@1.0\n"
            "requires=obme@0.3\nrequires_service=viblivion.actions@1.3\n", encoding="ascii")
        (package / "res").mkdir()
        # Also exercise parameter combinations absent from the released test spells.
        installed = stage / "native-mods/obme/res/effect-properties.luau"
        (package / "res/installed-properties.luau").write_bytes(installed.read_bytes())
        (package / "res/main.luau").write_text("""
local on = require("viblivion.actions").on
local log = require("viblivion.host").log
local groups = {[0x3c415]=1, [0xaa063]=2, [0x3c416]=1}
local resolve = require("./installed-properties")
local row = {extended=true, metadata={obmeHandler=0,flags=0,parameterB=45}, associatedItem=42, itemActorValue=44,
             globalValue=function(id) if id == 45 then return 2 end end}
local function value(property)
    row.property = property
    local edit = resolve(row)
    return if edit then edit.value else nil
end
assert(value("actorValue") == 44)
row.itemActorValue = 46
assert(value("actorValue") == 42)
assert(value("limit") == 2 and value("limitGroup") == 45)
row.metadata.parameterB = 47
assert(value("limit") == 0xffffffff)
row.metadata.flags, row.value = 0x80000, 1
assert(value("limit") == nil and value("limitGroup") == nil)
row.metadata.flags, row.selfIsPlayer, row.spellType = 0x90000, true, 4
assert(value("modifierPart") == 3)
row.selfIsPlayer = false
assert(value("modifierPart") == 1)
row.metadata.obmeHandler, row.itemScriptId = 0x46464553, 77
assert(value("scriptId") == 77)
row.itemScriptId = nil
assert(value("scriptId") == 42)
local observed = {}
on("OnResolveMagicEffect", function(e)
    if e.property == "modifierPart" and e.effectId == 0x54505352 and e.selfIsPlayer then
        assert(e.value >= 0 and e.value <= 3)
        observed.modifier = true
    end
    if not groups[e.spellId] or not e.selfIsPlayer then return end
    if e.property == "limit" then
        assert(e.globalValue(0x3a) > 0 and e.globalValue(0x14) == nil)
        observed.limit = true
        return {value=1}
    elseif e.property == "limitGroup" then
        return {value=groups[e.spellId]}
    end
end)
return {onFrame=function()
    for field in observed do log("resolved " .. field) end
    table.clear(observed)
end}
""", encoding="ascii")
        spells = ("03C415", "0AA063", "03C416")
        for index, spell in enumerate(spells):
            (stage / f"property-cast-{index}.txt").write_text(f'''scn SummonProbe
ref spell
begin gamemode
set spell to GetFormFromMod "Oblivion.esm" "{spell}"
player.SetAV Conjuration 100
player.SetAV Magicka 10000
SetNthEIDuration 120 spell 0
player.AddSpell spell
player.Cast spell player
end''', encoding="ascii")
        query = ["scn ReadSummons", "long i", "long n", "ref spell", "ref first", "ref second", "ref third",
                 "long a", "long b", "long c", "begin gamemode"]
        for label, spell in zip(("first", "second", "third"), spells):
            query.append(f'set {label} to GetFormFromMod "Oblivion.esm" "{spell}"')
        query.extend(["set n to player.GetAECount", "set i to 0", "while i < n",
                      "set spell to player.GetNthAEMagicItem i", "if spell == first", "set a to 1",
                      "elseif spell == second", "set b to 1", "elseif spell == third", "set c to 1",
                      "endif", "let i += 1", "loop", 'PrintToConsole "summons %.0f %.0f %.0f" a b c', "end"])
        (stage / "property-read.txt").write_text("\n".join(query), encoding="ascii")
        run = name + "-properties"
        run_game(stage, ini, run, None, "ALMActive", "set value to 1",
                 ["summons 1 1 0", "summons 0 1 1"], later_commands=[
                     (2, "RunScriptFile alm-remove.txt"), (3, "RunScriptFile alm-cast.txt"),
                     (6, "RunScriptFile property-cast-0.txt"), (11, "RunScriptFile property-cast-1.txt"),
                     (16, "RunScriptFile property-read.txt"), (17, "RunScriptFile property-cast-2.txt"),
                     (22, "RunScriptFile property-read.txt")], quit_after=24)
        log = (stage / (run + "-obse.log")).read_text(errors="replace")
        for field in ("limit", "modifier"):
            assert f"test.effect-properties: resolved {field}" in log, field
        assert "disabled a failed gameplay callback" not in log
        print("Verified ordered modifier resolution, global reads, and independent summon groups", flush=True)


def check_vanilla_dispel(stage, ini, name):
    prefs = stage / "native-mods/preferences.ini"
    previous = prefs.read_bytes() if prefs.exists() else None
    plugins = stage / "Plugins.txt"
    previous_plugins = plugins.read_bytes()
    try:
        with prefs.open("ab") as settings:
            settings.write(b"\n[obme]\nenabled=0\n")
        # Av Latta's startup script requires OBME. Exercise the base game's Light
        # and Dispel spells in the pre-Av-Latta save for the disabled-package case.
        plugins.write_bytes(b"\n".join(line for line in previous_plugins.splitlines()
                                       if not line.lower().startswith((b"av latta", b"obme "))) + b"\n")
        run = name + "-vanilla"
        (stage / "alm-read-light.txt").write_text('''scn ReadLight
ref spell
long i
long count
float duration
begin gamemode
set spell to GetFormFromMod "Oblivion.esm" "0A9826"
set count to player.GetAECount
set i to 0
set duration to 0
while i < count
 if player.GetNthActiveEffectMagicItem i == spell
  set duration to player.GetNthAEDuration i
 endif
 let i += 1
loop
PrintToConsole "Light-duration %.2f" duration
end''', encoding="ascii")
        (stage / "alm-strong-dispel.txt").write_text('''scn StrongDispel
ref spell
begin gamemode
set spell to GetFormFromMod "Oblivion.esm" "08D1E9"
SetNthEIMagnitude 1000 spell 0
player.SetAV Magicka 100000
player.Cast spell player
end''', encoding="ascii")
        trace = run_game(stage, ini, run, None, "GuestInput", '''set value to IsPluginInstalled "OBME"
PrintToConsole "OBME-loaded %.0f" value
set spell to GetFormFromMod "Oblivion.esm" "0A9826"
player.SetAV Illusion 100
player.SetAV Magicka 1000
player.AddSpell spell
player.Cast spell player''', ["OBME-loaded 0"], declarations="ref spell", later_commands=[
            (5, "RunScriptFile alm-read-light.txt"), (6, "RunScriptFile alm-dispel.txt"),
            (10, "RunScriptFile alm-read-light.txt"), (11, "RunScriptFile alm-strong-dispel.txt"),
            (15, "RunScriptFile alm-read-light.txt")], quit_after=17)
        durations = re.findall(r"con: Light-duration ([0-9.]+)", trace)
        assert durations == ["120.00", "120.00", "0.00"], durations
        print("Verified vanilla weak and full Dispel with the OBME package disabled", flush=True)
    finally:
        plugins.write_bytes(previous_plugins)
        if previous is None:
            prefs.unlink(missing_ok=True)
        else:
            prefs.write_bytes(previous)


def check_cosave_failure(stage, ini, name):
    """Make the pending path unwritable for one new slot in the disposable game."""
    slot = "RecoveryProbe" + uuid4().hex[:8]
    path = stage / "Saves" / (slot + ".obse")
    pending = path.with_suffix(".obse.pending")
    first = path.with_suffix(".obse.previous-0")
    recovered = path.with_suffix(".obse.previous-1")
    pending.mkdir()
    try:
        first.write_bytes(b"earlier backup")
        path.write_bytes(b"previous slot")
        run_game(stage, ini, name + "-recovery", None, "GuestInput",
                 'PrintToConsole "Recovery-ready"', ["Recovery-ready"], write_save=slot)
        assert path.with_suffix(".ess").stat().st_size > 0
        assert not path.exists() and recovered.read_bytes() == b"previous slot"
        assert first.read_bytes() == b"earlier backup"
        print("Verified failed co-save separation and preservation of both backups", flush=True)
    finally:
        pending.rmdir()


def check_link_page(stage, ini, name):
    pane = r"CFG_background\CFG_page\CFG_page_window\CFG_page_window_pane"
    query_file(stage, "alm-pick.txt", f'''set value to GetModIndex "Av Latta Magicka.esp"
ClickMenuButton "{pane}\\%.0f" value 1011''')
    query_file(stage, "alm-page.txt", f'''let label := GetMenuStringValue "CFG_background\\CFG_title\\string" 1011
PrintToConsole "ALM-menu-title %z" label
set value to LINK.totalsettings
PrintToConsole "ALM-menu-count %.0f" value
let label := GetMenuStringValue "{pane}\\1\\user1" 1011
PrintToConsole "ALM-menu-first %z" label''')
    run_game(stage, ini, name + "-link", None, "ALMActive", "set value to GetQuestRunning LINK",
             ["ALM-menu-title Av Latta Magicka", "ALM-menu-count 72", "ALM-menu-first Total Magicka"],
             later_commands=[(3, "OpenPauseMenu"), (5, 'ClickMenuButton "#7" 1013'),
                             (7, 'ClickMenuButton "#9" 1015'), (12, "RunScriptFile alm-pick.txt"),
                             (17, "RunScriptFile alm-page.txt")], quit_after=19)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("stage", type=Path, help="Disposable installed game with all mods and Saves/GuestInput.ess")
    parser.add_argument("ini", type=Path, help="Base Oblivion.ini for the test game")
    parser.add_argument("--name", default="av-latta", help="Prefix for the output logs in the stage")
    parser.add_argument("--link", action="store_true", help="Verify the settings page with LINK 1.4 installed")
    parser.add_argument("--hooks", action="store_true", help="Verify effect hooks, modifier routing, summon caps, and vanilla fallback")
    args = parser.parse_args()
    stage = args.stage.resolve()
    ini = args.ini.read_text(encoding="latin1").replace("\n", "\r\n")
    check_av_latta(stage, ini, args.name)
    if args.hooks:
        check_reader_isolation(stage, ini, args.name)
        check_magic_hooks(stage, ini, args.name)
        check_effect_properties(stage, ini, args.name)
        check_vanilla_dispel(stage, ini, args.name)
        check_cosave_failure(stage, ini, args.name)
    if args.link:
        check_link_page(stage, ini, args.name)
