"""Load the shipped package and independent message filters in the real host."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

example = Path(__file__).resolve().parents[3] / "sdk/luau/examples/area-harvest"
with tempfile.TemporaryDirectory() as tmp:
    stage = Path(tmp)
    exe = shutil.copy2(sys.argv[1], stage)
    mods = stage / "native-mods"
    shutil.copytree(example, mods / example.name)
    for name, hook in {
        "test.first": """
        if not e.isNotice and e.text == "subtitle" then return {text = "caption"} end
        if e.text == "rewrite" then return {text = "edited"} end
        if e.text == "hide" then return {cancel = true} end
        """,
        "test.second": """
        if e.text == "edited" then return {text = e.text .. " twice"} end
        if e.text == "hide" then assert(e.cancel) return {cancel = false} end
        """,
        "test.invalid": """
        if e.text == "invalid" then return {text = string.rep("X", 2049), cancel = true} end
        """,
    }.items():
        folder = mods / name
        (folder / "res").mkdir(parents=True)
        (folder / "mod.ini").write_text(
            f"id={name}\nversion=1.0\nruntime=viblivion.luau@1.0\n"
            "requires_service=viblivion.actions@1.4\nrequires_service=viblivion.world@1.1\n")
        (folder / "res/main.luau").write_text("""
local world = require("viblivion.world")
require("viblivion.actions").on("OnMessage", function(e)
    assert(not world.activate(42) and not world.notify("recursive"))
""" + hook + """
end)
return {}
""")
    subprocess.run([exe, "area-harvest"], cwd=stage, check=True, timeout=30)
