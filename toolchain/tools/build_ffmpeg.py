# Builds the minimal FFmpeg (build_ffmpeg.sh) in WSL into toolchain/ffmpeg (git-excluded), plus MSVC import libs.
#
#   python -I toolchain/tools/build_ffmpeg.py [--target win64|linux-x86_64] [--dest DIR] [--distro NAME]
#
# Needs a WSL distro (--distro or FFMPEG_WSL_DISTRO) with curl, xz-utils, make, nasm and, for win64, mingw-w64.
import argparse, glob, os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'toolchain'))
from build_x64 import load_env  # noqa: E402


def wsl(distro, *args, **kw):
    return subprocess.run(['wsl', '-d', distro, '--cd', '~', '--'] + list(args), **kw)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--target', default='win64', choices=('win64', 'linux-x86_64', 'linux-aarch64'))
    ap.add_argument('--dest')
    ap.add_argument('--distro', default=os.environ.get('FFMPEG_WSL_DISTRO', 'Ubuntu'))
    a = ap.parse_args()
    dest = os.path.abspath(a.dest or os.path.join(ROOT, 'toolchain', 'ffmpeg' if a.target == 'win64'
                                                  else 'ffmpeg-' + a.target))
    prefix = wsl(a.distro, 'wslpath', '-a', dest.replace('\\', '/'), capture_output=True, text=True).stdout.strip()
    if not prefix:
        sys.exit(f'WSL distro {a.distro} cannot map {dest}')
    script = open(os.path.join(HERE, 'build_ffmpeg.sh'), 'rb').read().replace(b'\r\n', b'\n')
    if wsl(a.distro, 'bash', '-s', '--', a.target, prefix, input=script).returncode:
        sys.exit('FFmpeg build failed')
    if a.target != 'win64':
        return
    # dlltool's import libs and .dll.a are for MinGW; MSVC gets lib.exe's.
    for f in glob.glob(os.path.join(dest, 'bin', '*.lib')) + glob.glob(os.path.join(dest, 'lib', '*.dll.a')):
        os.remove(f)
    env = load_env()
    lib = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'lib.exe')
    for d in glob.glob(os.path.join(dest, 'lib', '*.def')):
        out = os.path.join(dest, 'lib', os.path.basename(d).rsplit('-', 1)[0] + '.lib')
        p = subprocess.run([lib, '/nologo', '/machine:x64', '/def:' + d, '/out:' + out], env=env,
                           capture_output=True, text=True)
        if p.returncode:
            sys.exit(p.stdout + p.stderr)
        os.remove(out[:-4] + '.exp')
    dlls = sorted(os.listdir(os.path.join(dest, 'bin')))
    size = sum(os.path.getsize(os.path.join(dest, 'bin', f)) for f in dlls)
    print(f'{dest}: {", ".join(dlls)} ({size / 1048576:.2f} MiB)')


if __name__ == '__main__':
    main()
