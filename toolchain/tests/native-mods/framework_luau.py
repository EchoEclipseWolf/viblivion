"""Load independently packaged native and Luau mods using their public manifests."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

probe, framework, native_only, binding_probe = map(Path, sys.argv[1:])
sdk = Path(__file__).resolve().parents[3] / "sdk"
with tempfile.TemporaryDirectory() as folder:
    stage = Path(folder)
    exe = shutil.copy2(probe, stage)
    mods = stage / "native-mods"
    provider = mods / "zzz"
    provider.mkdir(parents=True)
    shutil.copy2(framework, provider)
    shutil.copy2(sdk / "native/examples/framework/mod.ini", provider)
    def script(name, imports, source):
        root = mods / name
        (root / "res").mkdir(parents=True)
        (root / "mod.ini").write_text(f"id={name}\nversion=1.0\nruntime=viblivion.luau@1.0\n{imports}")
        (root / "res/main.luau").write_text(source)

    script("aaa", "requires_service=example.world@1.1", """
local world = require("example.world")
assert(world == require("example.world", 1) and world.snapshot().entries == 0)
assert(not pcall(function() world.snapshot = nil end))
assert(not pcall(world.snapshot, true))
assert(not pcall(world.snapshot, function() end))
local cyclic = {} cyclic[1] = cyclic
assert(not pcall(world.snapshot, cyclic))
assert(not pcall(require, "example.world", 2))
return {onEvent = function(event)
    if event.kind == "gameLoaded" then
        local info = world.snapshot()
        assert(info.entries == 1 and info.playerId == 20)
        require("viblivion.host").log("framework snapshot received")
    end
end}
""")
    echo = mods / "echo"
    echo.mkdir()
    shutil.copy2(binding_probe, echo / framework.name)
    (echo / "mod.ini").write_text("id=echo\nversion=1.0\nprovides=fixture.values@2.3\nrequires_service=viblivion.luau-bindings@1.0")
    script("values", "optional_service=fixture.values@2.2", r"""
local echo = require("fixture.values", 2).echo
local flag, n, hole, data = echo(true, 4.5, nil, {list = {"A\0Z", false}, enabled = true})
assert(flag and n == 4.5 and hole == nil and data.enabled and data.list[1] == "A\0Z" and data.list[2] == false)
assert(not pcall(echo, string.rep("x", 65537)) and not pcall(echo, math.huge))
assert(not pcall(echo, {1, label = "mixed"}) and not pcall(echo, {[99999] = "sparse"}))
assert(not pcall(require, "fixture.values"))
return {}
""")
    for name, imports in [("undeclared", ""), ("incompatible", "optional_service=example.world@1.2")]:
        script(name, imports, 'assert(not pcall(require,"example.world")) return {}')
    def run():
        return subprocess.run([exe], capture_output=True, text=True, check=True, timeout=20).stdout
    log = run()
    assert "framework snapshot received" in log and "initialization failed" not in log, log
    # A provider exporting only the native ABI cannot accidentally be called as a Luau module.
    shutil.copy2(native_only, provider / framework.name)
    (provider / "mod.ini").write_text("id=alternative\nversion=1.0\nprovides=example.world@1.2")
    log = run()
    assert "alternative: active" in log and "aaa: script initialization failed" in log, log
