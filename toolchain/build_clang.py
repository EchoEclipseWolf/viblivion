# Clang build through CMakeLists.txt.
#   Windows: python -I toolchain\build_clang.py        clang-cl + lld-link into build\clang (MSVC env from vcvars64)
#   Linux:   python3 -I toolchain/build_clang.py       clang + lld into build/linux
# -k keeps going past failing units; errors go to <out>/errors.txt, one block per failing unit.
import argparse, json, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WIN = os.name == 'nt'
LLVM = r'C:\Program Files\LLVM\bin'


def win_env():
    sys.path.insert(0, os.path.join(ROOT, 'toolchain'))
    import build_x64
    env = dict(build_x64.load_env())
    cmake = os.path.join(env.get('VSINSTALLDIR', r'C:\Program Files\Microsoft Visual Studio\2022\Community'),
                         r'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin')
    env['PATH'] = os.pathsep.join([LLVM, cmake, env['PATH']])
    env['CMAKE_EXE'] = os.path.join(cmake, 'cmake.exe')
    return env


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-k', action='store_true', help='keep going past errors')
    ap.add_argument('-j', type=int, default=0)
    ap.add_argument('--out', default='')
    ap.add_argument('targets', nargs='*')
    a = ap.parse_args()
    out = a.out or os.path.join(ROOT, 'build', 'clang' if WIN else 'linux')
    env = win_env() if WIN else dict(os.environ)
    if not os.path.exists(os.path.join(out, 'build.ninja')):
        cfg = [env.get('CMAKE_EXE', 'cmake'), '-G', 'Ninja', '-S', ROOT, '-B', out, '-DCMAKE_BUILD_TYPE=RelWithDebInfo']
        if WIN:
            t = lambda n: '-D%s=%s/%s.exe' % (n[0], LLVM.replace('\\', '/'), n[1])   # full paths: CMake keeps AR as given
            cfg += [t(n) for n in (('CMAKE_C_COMPILER', 'clang-cl'), ('CMAKE_CXX_COMPILER', 'clang-cl'),
                                   ('CMAKE_LINKER', 'lld-link'), ('CMAKE_AR', 'llvm-lib'), ('CMAKE_MT', 'llvm-mt'),
                                   ('CMAKE_RC_COMPILER', 'llvm-rc'))]
        else:
            cfg += ['-DCMAKE_C_COMPILER=clang', '-DCMAKE_CXX_COMPILER=clang++']
        r = subprocess.run(cfg, env=env, capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout[-3000:] + r.stderr[-3000:])
    cmd = [env.get('CMAKE_EXE', 'cmake'), '--build', out, '--'] + (['-k', '0'] if a.k else []) + (['-j', str(a.j)] if a.j else []) + a.targets
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, errors='replace')
    log = p.stdout + p.stderr
    open(os.path.join(out, 'build.log'), 'w').write(log)
    # One block per failed unit: the FAILED line and its first error lines.
    blocks, cur = [], None
    for line in log.splitlines():
        if line.startswith('FAILED:'):
            cur = [line]
            blocks.append(cur)
        elif cur is not None and (' error' in line or 'error:' in line) and len(cur) < 6:
            cur.append(line[:300])
    open(os.path.join(out, 'errors.txt'), 'w').write('\n'.join('\n'.join(b) for b in blocks))
    msgs = {}
    for line in log.splitlines():
        m = re.search(r'error: (.*)', line)
        if m:
            k = re.sub(r"'[^']*'", "'X'", m.group(1))[:90]
            msgs[k] = msgs.get(k, 0) + 1
    print(f'exit {p.returncode}; {len(blocks)} failed steps; log {os.path.relpath(out, ROOT)}/build.log')
    for k, v in sorted(msgs.items(), key=lambda kv: -kv[1])[:15]:
        print(f'  {v:5d}  {k}')


if __name__ == '__main__':
    main()
