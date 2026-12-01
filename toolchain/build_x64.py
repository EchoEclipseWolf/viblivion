# Native x64 build with VS2022 (MSVC 14.4x), driven by the VS2005/VS2003 .vcproj files.
#   python -I toolchain\build_x64.py                    compile what is out of date
#   python -I toolchain\build_x64.py -p NiMain,BSShared only these projects
#   python -I toolchain\build_x64.py -f TESForm         only files whose path contains "TESForm"
#   python -I toolchain\build_x64.py --link             also archive libs and link build\x64\Oblivion.exe
#   python -I toolchain\build_x64.py --clean            delete build\x64 first
# Uses each vcproj's includes, defines, EH/RTTI and per-file settings; incremental via /sourceDependencies.
# Results: build\x64\report.json and build\x64\<project>\log\*.log.
# The 2005 DirectX SDK goes last on the include path, so only d3dx9*.h comes from it (avoids the HMONITOR
# redefinition).
import argparse, hashlib, json, os, re, shutil, subprocess, sys, time
import xml.etree.ElementTree as ET
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TC = os.path.join(ROOT, 'toolchain')
OUT = os.path.join(ROOT, 'build', 'x64')
DXSDK = os.path.join(TC, 'dxsdk_oct2005')
EXTRA_DEFINES = ['TES4_FPS_UNLOCK', 'TES4_OBSE', 'TES4_X64', 'TES4_PTR64', '_WIN32_WINNT=0x0601', 'WINVER=0x0601']
# Audit builds, e.g. TES4_X64_AUDIT_DEFINES=TES4_X64_AUDIT (rebuilds what it touches).
EXTRA_DEFINES += [d for d in os.environ.get('TES4_X64_AUDIT_DEFINES', '').split(';') if d]
# NO_STRICT: hkBsdSocket passes void* as HWND (as in build_havok.py).
FILE_DEFINES = {'hkBsdSocket.cpp': ['NO_STRICT']}
# Movies play through FFmpeg (minimal LGPL shared build from tools/build_ffmpeg.py); only these files see its headers.
FFMPEG = os.path.join(TC, 'ffmpeg')
FFMPEG_FILES = ('BinkFFmpeg.cpp', 'MovieDecoder.cpp')
FFMPEG_LIBS = ('avformat', 'avcodec', 'avutil', 'swscale')


def load_env():
    cache = os.path.join(OUT, 'env.json')
    if os.path.exists(cache):
        return json.load(open(cache))
    out = subprocess.run(['cmd.exe', '/c', os.path.join(TC, 'vcvars64-dump.cmd')], capture_output=True, text=True).stdout
    env = dict(l.split('=', 1) for l in out.splitlines() if '=' in l and not l.startswith('='))
    if 'VCToolsInstallDir' not in env:
        sys.exit('vcvarsall x64 failed')
    env['INCLUDE'] = env['INCLUDE'].rstrip(';') + ';' + os.path.join(DXSDK, 'Include')
    env['LIB'] = env['LIB'].rstrip(';') + ';' + os.path.join(DXSDK, 'Lib', 'x64')
    os.makedirs(OUT, exist_ok=True)
    json.dump(env, open(cache, 'w'), indent=0)
    return env


def projects():
    """(name, vcproj path, configuration) for every project in Oblivion.sln and Havok.sln."""
    res = []
    for sln, cfg in (('Havok.sln', 'Release|Win32'), ('Oblivion.sln', 'Release GOG|Win32')):
        text = open(os.path.join(ROOT, sln), encoding='utf-8-sig').read()
        for name, path in re.findall(r'Project\("[^"]*"\) = "([^"]+)", "([^"]+\.vcproj)"', text):
            res.append((name, os.path.join(ROOT, path), cfg))
    return res


def truthy(v):
    return v is not None and v.lower() in ('true', '1')


def cl_flags(t):
    # /Zc:threadSafeInit-: VS2005 local statics (the decomp names their guard variables)
    f = ['/O2', '/Oi', '/GF', '/Gy', '/Z7', '/MT', '/W3', '/bigobj', '/Zc:wchar_t', '/Zc:forScope', '/Zc:threadSafeInit-']
    eh = t.get('ExceptionHandling', '1')
    f.append('/EHsc' if eh in ('1', 'TRUE', 'true', '2') else '/EHs-c-')
    if t.get('RuntimeTypeInfo', 'true').lower() in ('false', '0'):
        f.append('/GR-')
    for d in filter(None, (t.get('PreprocessorDefinitions') or '').split(';')):
        f.append('/D' + d)
    if t.get('CompileAs') == '1':
        f.append('/TC')
    elif t.get('CompileAs') == '2':
        f.append('/TP')
    f += (t.get('AdditionalOptions') or '').split()
    return f


class Unit:
    def __init__(self, project, pdir, src, flags, includes):
        self.project, self.pdir, self.src, self.flags, self.includes = project, pdir, src, flags, includes
        stem = os.path.splitext(os.path.basename(src))[0]
        self.obj = os.path.join(OUT, project, 'obj', stem + '.obj')
        self.log = os.path.join(OUT, project, 'log', stem + '.log')
        self.dep = os.path.join(OUT, project, 'dep', stem + '.json')

    def args(self, cl):
        return ([cl, '/nologo', '/c'] + self.flags + ['/D' + d for d in EXTRA_DEFINES] +
                ['/I' + i for i in self.includes] + ['/Fo' + self.obj, '/sourceDependencies', self.dep, self.src])

    def key(self):
        return hashlib.sha1(' '.join(self.flags + self.includes + EXTRA_DEFINES).encode()).hexdigest()

    def up_to_date(self):
        if not (os.path.exists(self.obj) and os.path.exists(self.dep)):
            return False
        try:
            dep = json.load(open(self.dep, encoding='utf-8', errors='replace'))
        except ValueError:
            return False
        if dep.get('_key') != self.key():
            return False
        t = os.path.getmtime(self.obj)
        files = [self.src] + dep.get('Data', {}).get('Includes', [])
        return all(os.path.exists(p) and os.path.getmtime(p) <= t for p in files)


def collect(selected, file_filter):
    units = []
    for name, vcproj, cfgname in projects():
        if selected and name not in selected:
            continue
        root = ET.parse(vcproj).getroot()
        cfg = next(c for c in root.iter('Configuration') if c.get('Name') == cfgname)
        tool = next(t for t in cfg.iter('Tool') if t.get('Name') == 'VCCLCompilerTool')
        pdir = os.path.dirname(vcproj)
        inc = [os.path.normpath(os.path.join(pdir, i))
               for i in filter(None, (tool.get('AdditionalIncludeDirectories') or '').split(';'))
               if 'dxsdk_oct2005' not in i]
        for fe in root.iter('File'):
            rel = fe.get('RelativePath')
            if not rel.lower().endswith(('.cpp', '.c')):
                continue
            attrs = dict(tool.attrib)
            excluded = False
            for fc in fe.iter('FileConfiguration'):
                if fc.get('Name') == cfgname:
                    excluded = truthy(fc.get('ExcludedFromBuild'))
                    for t in fc.iter('Tool'):
                        if t.get('Name') == 'VCCLCompilerTool':
                            attrs.update(t.attrib)
            src = os.path.normpath(os.path.join(pdir, rel))
            if excluded or (file_filter and file_filter.lower() not in src.lower()):
                continue
            flags = cl_flags(attrs) + ['/D' + d for d in FILE_DEFINES.get(os.path.basename(src), [])]
            finc = inc
            if os.path.basename(src) in FFMPEG_FILES:
                flags.append('/DTES4_FFMPEG')
                finc = inc + [os.path.join(FFMPEG, 'include')]
            units.append(Unit(name, pdir, src, flags, finc))
    return units


ERR = re.compile(r'(?:error|fatal error) (C\d+|LNK\d+):')
WARN = re.compile(r'warning (C\d+):')


def compile_unit(u, cl, env):
    for d in (os.path.dirname(u.obj), os.path.dirname(u.log), os.path.dirname(u.dep)):
        os.makedirs(d, exist_ok=True)
    p = subprocess.run(u.args(cl), cwd=u.pdir, env=env, capture_output=True, text=True, errors='replace')
    out = p.stdout + p.stderr
    open(u.log, 'w', encoding='utf-8').write(out)
    if p.returncode == 0 and os.path.exists(u.dep):
        dep = json.load(open(u.dep, encoding='utf-8', errors='replace'))
        dep['_key'] = u.key()
        json.dump(dep, open(u.dep, 'w', encoding='utf-8'))
    elif os.path.exists(u.obj):
        os.remove(u.obj)
    errors = [l.strip() for l in out.splitlines() if ERR.search(l)]
    warns = WARN.findall(out)
    return {'project': u.project, 'file': os.path.relpath(u.src, ROOT), 'ok': p.returncode == 0,
            'errors': len(errors), 'error_codes': sorted(set(ERR.search(e).group(1) for e in errors)),
            'first_errors': errors[:5], 'warnings': warns}


def run(cmd, env, cwd=None):
    p = subprocess.run(cmd, env=env, cwd=cwd, capture_output=True, text=True, errors='replace')
    return p.returncode, p.stdout + p.stderr


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-p', '--projects', default='')
    ap.add_argument('-f', '--files', default='')
    ap.add_argument('-j', '--jobs', type=int, default=os.cpu_count())
    ap.add_argument('--link', action='store_true')
    ap.add_argument('--clean', action='store_true')
    a = ap.parse_args()
    if a.clean and os.path.isdir(OUT):
        shutil.rmtree(OUT)
    env = load_env()
    if not os.path.isdir(os.path.join(FFMPEG, 'include')):
        sys.exit('no FFmpeg in toolchain/ffmpeg: run python -I toolchain/tools/build_ffmpeg.py')
    cl = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'cl.exe')
    units = collect(set(filter(None, a.projects.split(','))), a.files)
    todo = [u for u in units if not u.up_to_date()]
    print(f'{len(units)} units, {len(todo)} to compile ({a.jobs} jobs)', flush=True)
    t0 = time.time()
    results = []
    with ThreadPoolExecutor(a.jobs) as ex:
        for i, r in enumerate(ex.map(lambda u: compile_unit(u, cl, env), todo), 1):
            results.append(r)
            if not r['ok']:
                print(f"  FAIL {r['file']}: {r['errors']} errors {r['error_codes']}", flush=True)
            if i % 100 == 0:
                print(f'  {i}/{len(todo)}', flush=True)

    # merge into the persistent report (files not rebuilt keep their last result)
    rpath = os.path.join(OUT, 'report.json')
    report = json.load(open(rpath)) if os.path.exists(rpath) else {}
    for r in results:
        report[r['file']] = r
    json.dump(report, open(rpath, 'w'), indent=1)
    allr = [report.get(os.path.relpath(u.src, ROOT)) for u in units]
    fails = [r for r in allr if r and not r['ok']]
    per = {}
    for r in allr:
        if r:
            s = per.setdefault(r['project'], [0, 0])
            s[0 if r['ok'] else 1] += 1
    codes, wcodes = {}, {}
    for r in allr:
        if not r:
            continue
        for c in r['error_codes']:
            codes[c] = codes.get(c, 0) + 1
        for w in r['warnings']:
            wcodes[w] = wcodes.get(w, 0) + 1
    print(f'compiled {len(todo)} in {time.time() - t0:.0f}s')
    for p_, (ok, bad) in sorted(per.items()):
        print(f'  {p_:22s} ok {ok:4d}  fail {bad:3d}')
    print('error codes (files):', dict(sorted(codes.items(), key=lambda kv: -kv[1])))
    print('64-bit warnings:', {k: wcodes.get(k, 0) for k in ('C4311', 'C4312', 'C4302', 'C4267', 'C4244')})

    if a.link:
        if fails:
            sys.exit(f'{len(fails)} units failed; not linking')
        link_all(units, env)


def link_all(units, env):
    bindir = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64')
    libdir = os.path.join(OUT, 'lib')
    os.makedirs(libdir, exist_ok=True)
    byproj = {}
    for u in units:
        byproj.setdefault(u.project, []).append(u.obj)
    libs = []
    for proj, objs in byproj.items():
        if proj == 'Oblivion':
            continue
        lib = os.path.join(libdir, proj + '.lib')
        rsp = os.path.join(libdir, proj + '.rsp')
        open(rsp, 'w').write('\n'.join(f'"{o}"' for o in objs))
        code, out = run([os.path.join(bindir, 'lib.exe'), '/nologo', '/MACHINE:X64', '/OUT:' + lib, '@' + rsp], env)
        if code:
            sys.exit(f'lib {proj} failed:\n{out}')
        libs.append(lib)
    exe = os.path.join(OUT, 'Oblivion.exe')
    syslibs = ('kernel32 user32 gdi32 advapi32 shell32 ole32 version winmm comctl32 wsock32 uuid dinput8 dsound '
               'dxguid d3d9 d3dx9 strmiids').split()
    rsp = os.path.join(OUT, 'link.rsp')
    open(rsp, 'w').write('\n'.join([f'"{o}"' for o in byproj.get('Oblivion', [])] + [f'"{l}"' for l in libs] +
                                    [l + '.lib' for l in syslibs] +
                                    [f'"{os.path.join(FFMPEG, "lib", l + ".lib")}"' for l in FFMPEG_LIBS] +
                                    [f'"{os.path.join(ROOT, "build", "link", "Oblivion.res")}"']))
    code, out = run([os.path.join(bindir, 'link.exe'), '/nologo', '/MACHINE:X64', '/SUBSYSTEM:WINDOWS', '/DEBUG',
                     '/OPT:REF', '/OPT:ICF', '/MAP:' + os.path.join(OUT, 'Oblivion.map'), '/OUT:' + exe, '@' + rsp], env)
    open(os.path.join(OUT, 'link.log'), 'w').write(out)
    unresolved = len(re.findall(r'LNK2001|LNK2019', out))
    print(f'link exit {code}; {unresolved} unresolved-symbol errors; log build\\x64\\link.log')


if __name__ == '__main__':
    main()
