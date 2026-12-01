# Fetch an official DXVK release (github.com/doitsujin/dxvk), check its SHA-256 and copy one architecture's d3d9.dll
# next to a game exe, so the build renders through Vulkan instead of the system Direct3D 9.
#
#   python -I get_dxvk.py <run folder> [--arch x64|x32] [--version 3.2]
#
# Only the d3d9.dll is installed: the game imports nothing else from DXVK. The archive is downloaded to (and the
# release extracted in) a fresh temporary folder that is deleted afterwards. Never point this at the Steam game folder
# of a 32-bit install you want to keep on another DXVK build (it overwrites d3d9.dll there).
# The x64 port picks up an app-local d3d9.dll first (NiDX9Renderer::CreateDirect3D LoadLibraryA("D3D9.DLL") and the
# d3d9 import both resolve to the exe folder before System32). Delete the dll to go back to native D3D9.
# DXVK writes <exe>_d3d9.log in the working folder and its shader cache to %LOCALAPPDATA%\dxvk unless
# DXVK_SHADER_CACHE_PATH is set.
import argparse, hashlib, os, shutil, sys, tarfile, tempfile, urllib.request

# Pinned release archives: version -> SHA-256 of dxvk-<version>.tar.gz as downloaded from the GitHub release.
KNOWN = {
    '3.2': '17449ed21602377971289eb2984750699825ac1bac3bbfa2426b2bba0f355692',
}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dest')
    ap.add_argument('--arch', default='x64', choices=('x64', 'x32'))
    ap.add_argument('--version', default='3.2')
    a = ap.parse_args()
    if a.version not in KNOWN:
        sys.exit(f'unknown DXVK version {a.version}; add its archive SHA-256 to KNOWN first')
    if not os.path.isdir(a.dest):
        sys.exit(f'no folder {a.dest}')
    url = f'https://github.com/doitsujin/dxvk/releases/download/v{a.version}/dxvk-{a.version}.tar.gz'
    tmp = tempfile.mkdtemp(prefix='dxvk-')
    try:
        archive = os.path.join(tmp, 'dxvk.tar.gz')
        print('downloading', url)
        with urllib.request.urlopen(url) as r, open(archive, 'wb') as f:
            shutil.copyfileobj(r, f)
        digest = hashlib.sha256(open(archive, 'rb').read()).hexdigest()
        if digest != KNOWN[a.version]:
            sys.exit(f'SHA-256 mismatch: got {digest}, expected {KNOWN[a.version]}')
        member = f'dxvk-{a.version}/{a.arch}/d3d9.dll'
        with tarfile.open(archive) as t:
            src = t.extractfile(t.getmember(member))
            with open(os.path.join(a.dest, 'd3d9.dll'), 'wb') as out:
                shutil.copyfileobj(src, out)
        print(f'installed DXVK {a.version} {a.arch} d3d9.dll in {a.dest}')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    main()
