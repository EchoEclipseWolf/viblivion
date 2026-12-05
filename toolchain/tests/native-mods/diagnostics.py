"""Exercise the standalone tool DLLs and a Luau consumer using the same services."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

examples = Path(__file__).resolve().parents[3] / "sdk/native/examples"
with tempfile.TemporaryDirectory() as tmp:
    stage = Path(tmp)
    exe = shutil.copy2(sys.argv[1], stage)
    for name, binary in zip(("script-activity", "actor-inspector"), sys.argv[2:]):
        pkg = stage / "native-mods" / name
        pkg.mkdir(parents=True)
        shutil.copy2(binary, pkg)
        shutil.copy2(examples / name / "mod.ini", pkg)
    for name in ("path-grid-viewer", "path-edge-probe"):
        shutil.copytree(examples.parents[1] / "luau/examples" / name, stage / "native-mods" / name)
    pkg = stage / "native-mods" / "reader"
    (pkg / "res").mkdir(parents=True)
    imports = ("activity", "shortcuts", "overlay", "actor-details", "navigation", "world-draw")
    (pkg / "mod.ini").write_text(
        "id=test.reader\nversion=1.0\nruntime=viblivion.luau@1.0\nrequires_service=viblivion.settings@1.2\n" +
        "".join(f"requires_service=viblivion.{module}@1.0\n" for module in imports)
    )
    (pkg / "res/main.luau").write_text("""
local activity = require("viblivion.activity")
local keys = require("viblivion.shortcuts")
local overlay = require("viblivion.overlay")
local details = require("viblivion.actor-details")
assert(keys.add("read", "Read sample", 0x3c))
local nav = require("viblivion.navigation")
local draw = require("viblivion.world-draw")
assert(not pcall(require, "viblivion.navigation-edit"))
assert(keys.add("grid", "Second grid viewer", 0x40))
local settings = require("viblivion.settings")
local state = {}
assert(settings.add("distance", {label="Distance", suffix=" m", minimum=-10, maximum=10, step=2, initial=-4}))
assert(settings.bind("distance", state) and state.distance == -4)
local grid = false
return {onFrame = function()
    state.distance = 6
    if keys.pressed("grid") then grid = not grid end
    if grid then
        assert(nav.cells()[1].id == 42 and nav.cells()[1].pointSlots == 2)
        local page = nav.read(42, 2, 1)
        assert(page.points[1] == nil and page.points[2].preferred)
        assert(#page.edges == 0 or page.edges[1].from == 2)
        local key = 42 * 65536
        assert(not pcall(draw.group, key, 17, function() error("abort") end))
        assert(draw.group(key, 18, function() end)) -- matching keys in different packages are independent
    end
    if not keys.pressed("read") then return end
    local sample = assert(activity.sample())
    assert(activity.sample() == sample and table.isfrozen(sample.rows))
    assert(sample.seconds >= 1)
    local fast, slow, parent, self
    for _, row in sample.rows do
        if row.name == "Fast" then fast = row end
        if row.name == "Slow" then slow = row end
        if row.name == "Outer" then parent = row end
        if row.name == "test.reader" then self = row end
    end
    assert(fast.calls == 120 and slow.calls == 1 and slow.selfNs >= 12000000)
    assert(parent.calls == 1 and parent.selfNs < slow.selfNs and self.kind == 1)
    local info = assert(details.inspect(2))
    local x, y = overlay.project(details.anchor(2))
    assert(info.level == 9 and info.packageName == "TownPatrol" and info.attributes.strength == 71)
    assert(overlay.panel(3, x, y, true, info.name, "Verified", {{"test", "", 0.5}}))
end}
""")
    (stage / "native-mods/preferences.ini").write_text("[tools.path-edge-probe]\nenabled=0\n")
    subprocess.run([exe, "diagnostic-tools"], cwd=stage, check=True)
