"""Run real Luau source packages and an independent runtime through the desktop loader."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

probe, provider = map(Path, sys.argv[1:3])
binary = sys.argv[3]
example = Path(__file__).resolve().parents[3] / 'sdk/luau/examples/combat-journal'
runtime = 'runtime=viblivion.luau@1.0'


def package(root, name, source, declarations=runtime):
    mod = root / name
    (mod / 'res').mkdir(parents=True)
    (mod / 'mod.ini').write_text(f'id={name}\nversion=1.0\n{declarations}\n')
    (mod / 'res/main.luau').write_text(source, encoding='utf-8')
    return mod


def run(stage, *args):
    return subprocess.run([stage / probe.name, *args], check=True, capture_output=True,
                          text=True, timeout=20).stdout


with tempfile.TemporaryDirectory() as folder:
    stage = Path(folder)
    shutil.copy2(probe, stage)
    mods = stage / 'native-mods'
    shutil.copytree(example, mods / 'journal')
    # Independent subjects have different configuration, caches, VMs and co-save IDs.
    source = """
local h = require("viblivion.host")
local ok, m = pcall(require, "./lib/a")
assert(ok, m)
assert(m == require("./lib/../lib/a") and m.answer == 42)
assert(os == nil and io == nil and loadstring == nil and debug == nil)
assert(not pcall(require, "viblivion.actors"))
assert(type(h.lookupForm("Oblivion.esm", 0x14)) == "nil" and not h.writeSave(1, "init"))
local label = h.config("test", "label")
return {onEvent = function(e)
    if e.kind == "gameLoaded" then
        assert(type(h.readSave()) == "nil")
        assert(h.writeSave(17, label .. "\\0bytes"))
        m.answer += 1
    elseif e.kind == "healthDamage" then
        local schema, bytes = h.readSave()
        assert(schema == 17 and bytes == label .. "\\0bytes" and m.answer == 43)
        assert(h.writeSave(0, nil) and h.readSave() == nil)
        h.log("isolated " .. label)
    end
end}
"""
    for name in ('first', 'second'):
        mod = package(mods, name, source)
        (mod / 'config.ini').write_text(f'[test]\nlabel={name}')
        (mod / 'res/lib').mkdir()
        (mod / 'res/lib/a.luau').write_text('return require("../shared")')
        (mod / 'res/shared.luau').write_text('return {answer=42}')

    cases = {
        'bad-syntax': ('local =', 'main:1'),
        'bad-main': ('return true', 'main must return a table'),
        'bad-event': ('return {onEvent=12}', 'onEvent must be a function'),
        'cycle': ('require("./main")', 'cyclic require'),
        'missing': ('require("./missing")', 'unknown module'),
        'outside': ('require("../other")', 'import outside package'),
        'absolute': ('require("C:/mods/file")', 'non-relative import'),
        'timeout': ('while true do end', 'deadline exceeded'),
        'oom': ('return table.create(20000000, 1)', 'memory'),
        'too-large': (' ' * (128 * 1024 + 1), 'source limit exceeded'),
        'partial': ('error("activation failed here")', 'activation failed here'),
        'event-timeout': ('return {onEvent=function() while true do pcall(function() while true do end end) end end}', 'deadline exceeded'),
        'event-error': ('return {onEvent=function() error("callback failed here") end}', 'callback failed here'),
    }
    for name, (script, _) in cases.items():
        package(mods, name, script)
    late = package(mods, 'late', 'return {onEvent=function() require("./late") end}')
    (late / 'res/late.luau').write_text('return true')
    many = package(mods, 'many', 'return {}')
    for index in range(64):
        (many / 'res' / f'm{index}.luau').write_text('return true')
    total = package(mods, 'total', 'return {}')
    for index in range(9):
        (total / 'res' / f'm{index}.luau').write_bytes(b' ' * (128 * 1024))
    linked = package(mods, 'linked', 'return {}')
    link = linked / 'res/linked.luau'
    try:
        link.symlink_to(mods / 'first/res/shared.luau')
    except OSError:
        pass  # Creating symlinks can require privileges on Windows.
    wrong = package(mods, 'mixed', 'return {}')
    (wrong / binary).touch()
    package(mods, 'wrong-type', 'return {}', 'runtime=viblivion.actors@1.0')
    package(mods, 'wrong-version', 'return {}', 'runtime=viblivion.luau@2.0')
    fw = package(mods, 'zz-runtime', '', 'provides_runtime=test.runtime@1.2')
    shutil.copy2(provider, fw / binary)
    package(mods, 'invalid-export', 'return {}', runtime + '\nprovides=test.runtime@1.2')
    persistent = package(mods, 'persistent', '', 'runtime=test.runtime@1.2')
    (persistent / 'config.ini').write_text('[probe]\nkeep_alive=true\nlabel=survives both events')
    subject = package(mods, 'external', '', 'runtime=test.runtime@1.1')
    (subject / 'config.ini').write_text('[probe]\nlabel=external subject config')
    log = run(stage)
    for name, (_, expected) in cases.items():
        assert any(f'{name}: ' in line and expected in line for line in log.splitlines()), (name, log)
    for text in ('first: isolated first', 'second: isolated second', 'mixed: runtime package also contains',
                 'wrong-type: service is not a script runtime', 'requires service viblivion.luau@2.0',
                 'external: external subject config', 'late: ', 'import modules during activation',
                 'example.script-journal: world visits 1', 'example.script-journal: damage First actor health=75.50'):
        assert text in log, (text, log)
    if link.is_symlink():
        assert 'linked: linked resources are unsupported' in log, log
    assert 'many: package source limit exceeded' in log and 'total: package source limit exceeded' in log, log
    assert 'invalid-export: script packages cannot export native tables' in log, log
    assert log.count('external: external runtime event') == log.count('external: external runtime instance released') == 1, log
    assert log.count('persistent: external runtime event') == 2 and log.count('persistent: external runtime instance released') == 1, log
    assert log.count('callback failed here') == 1, log
    for name in ('event-timeout', 'event-error', 'late'):
        assert log.count(f'{name}: script callbacks disabled') == 1, log

with tempfile.TemporaryDirectory() as folder:
    stage = Path(folder)
    shutil.copy2(probe, stage)
    shutil.copytree(example, stage / 'native-mods/journal')
    log = run(stage, 'actors')
    assert 'gameLoaded First actor health=75.50' in log and 'newGame Second actor health=25.25' in log, log
    assert 'script callbacks disabled' not in log, log
    log = run(stage, 'no-actors')
    assert 'requires service viblivion.actors' in log and 'world visits' not in log, log
print('Luau packages, runtime contracts, limits, isolation and world lifecycle passed.')
