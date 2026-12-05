"""Check replacement, failed dependent rollback, callback order and legacy pointer lifetime."""
from pathlib import Path
import platform
import shutil
import subprocess
import sys
import tempfile

def test(legacy):
    with tempfile.TemporaryDirectory() as folder:
        root = Path(folder)
        exe = shutil.copy2(sys.argv[1], root)
        ext = Path(sys.argv[2]).suffix
        machine = "arm64" if platform.machine().lower() in ("aarch64","arm64") else "x64"
        binary = "windows-x64.dll" if sys.platform == "win32" else ("macos" if sys.platform == "darwin" else "linux") + "-" + machine + ext
        for name, dll, service in [("consumer",sys.argv[4],"requires_service"), ("provider",sys.argv[2],"provides")]:
            path=root/"native-mods"/name
            path.mkdir(parents=True)
            lifecycle="" if legacy and name=="consumer" else "live=framework\n"
            if name == "provider": lifecycle += "requires_service=viblivion.records@1.0\n"
            (path/"mod.ini").write_text(f"id={name}\nversion=1.0\n{service}=fixture.framework@1.0\n"+lifecycle)
            shutil.copy2(dll,path/binary)
        shutil.copy2(sys.argv[3],root/"new-image")
        result=subprocess.run([exe,"managed-legacy" if legacy else "managed"],cwd=root,text=True,capture_output=True,check=True)
        lines=result.stdout
        expected=[1,1] if legacy else [1,1,2]
        import re
        for owner in ("provider","consumer"):
            assert list(map(int,re.findall(rf"{owner}: frame revision (\d+)",lines)))==expected,lines
        if not legacy:
            for revision in (1,2):
                assert lines.index(f"consumer: retire revision {revision}") < lines.index(f"provider: retire revision {revision}"),lines
            assert "previous framework and consumers retained" in lines
        assert not list(root.glob("native-mods/*/.vib-*"))
test(False)
test(True)
