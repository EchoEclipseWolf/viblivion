# Builds Havok.sln (Release) with the VC++ Toolkit 2003, as the VS.NET 2003 IDE would, into
# build\vs\Havok\Release\*.lib.
# usage: python -I toolchain\build_havok.py [--clean]
import os, re, subprocess, sys, shutil
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TC = os.path.join(ROOT, 'toolchain')
VC71 = os.path.join(TC, 'vc71')
PSDK = os.path.join(TC, 'psdk')
OUT = os.path.join(ROOT, 'build', 'vs', 'Havok', 'Release')

env = dict(os.environ)
env['PATH'] = os.path.join(VC71, 'bin') + os.pathsep + env['PATH']
env['INCLUDE'] = os.pathsep.join([os.path.join(VC71, 'include'), os.path.join(PSDK, 'Include')])
env['LIB'] = os.pathsep.join([os.path.join(VC71, 'lib'), os.path.join(PSDK, 'Lib')])
# NO_STRICT: hkBsdSocket passes void* as HWND; only relaxes type-checking, same codegen.
FILE_DEFINES = {'hkBsdSocket.cpp': ['NO_STRICT']}

CL = os.path.join(VC71, 'bin', 'cl.exe')
LINK = os.path.join(VC71, 'bin', 'link.exe')


def projects():
    sln = open(os.path.join(ROOT, 'Havok.sln'), encoding='utf-8-sig').read()
    for name, path in re.findall(r'Project\("[^"]*"\) = "([^"]+)", "([^"]+\.vcproj)"', sln):
        yield name, os.path.join(ROOT, path)


def cl_flags(t):
    """Translate VS2003 VCCLCompilerTool attributes to cl switches."""
    f = []
    opt = t.get('Optimization')
    f += {'0': ['/Od'], '1': ['/O1'], '2': ['/O2'], '3': ['/Ox']}.get(opt, [])
    f += {'1': ['/Ob1'], '2': ['/Ob2']}.get(t.get('InlineFunctionExpansion'), [])
    if t.get('EnableIntrinsicFunctions') == 'TRUE': f.append('/Oi')
    if t.get('StringPooling') == 'TRUE': f.append('/GF')
    if t.get('ExceptionHandling', 'TRUE') == 'TRUE': f.append('/EHsc')
    f.append({'0': '/MT', '1': '/MTd', '2': '/MD', '3': '/MDd'}[t.get('RuntimeLibrary', '0')])
    if t.get('BufferSecurityCheck') == 'TRUE': f.append('/GS')
    if t.get('EnableFunctionLevelLinking') == 'TRUE': f.append('/Gy')
    if t.get('RuntimeTypeInfo') == 'FALSE': f.append('/GR-')
    elif t.get('RuntimeTypeInfo') == 'TRUE': f.append('/GR')
    f.append('/W' + t.get('WarningLevel', '1'))
    for d in filter(None, (t.get('PreprocessorDefinitions') or '').split(';')):
        f.append('/D' + d)
    return f


def build(name, vcproj, clean):
    root = ET.parse(vcproj).getroot()
    cfg = next(c for c in root.iter('Configuration') if c.get('Name') == 'Release|Win32')
    tool = next(t for t in cfg.iter('Tool') if t.get('Name') == 'VCCLCompilerTool')
    pdir = os.path.dirname(vcproj)
    inc = [os.path.normpath(os.path.join(pdir, i))
           for i in filter(None, (tool.get('AdditionalIncludeDirectories') or '').split(';'))]
    intdir = os.path.join(OUT, name)
    if clean: shutil.rmtree(intdir, ignore_errors=True)
    os.makedirs(intdir, exist_ok=True)

    groups = {}  # per-file overrides get their own cl invocation
    for fe in root.iter('File'):
        rel = fe.get('RelativePath')
        if not rel.lower().endswith(('.cpp', '.c')): continue
        ov = dict(tool.attrib)
        for fc in fe.iter('FileConfiguration'):
            if fc.get('Name') == 'Release|Win32':
                for t in fc.iter('Tool'):
                    if t.get('Name') == 'VCCLCompilerTool': ov.update(t.attrib)
        key = tuple(cl_flags(ov) + ['/D' + d for d in FILE_DEFINES.get(os.path.basename(rel), [])])
        groups.setdefault(key, []).append(os.path.normpath(os.path.join(pdir, rel)))

    print(f'== {name}: {sum(map(len, groups.values()))} files', flush=True)
    for key, files in groups.items():
        flags = ['/nologo', '/c', '/FD'] + list(key) + ['/I' + i for i in inc]
        rsp = os.path.join(intdir, 'cl.rsp')
        with open(rsp, 'w') as r:
            r.write('\n'.join(f'"{a}"' if ' ' in a else a for a in flags +
                              [f'/Fo{intdir}\\', f'/Fd{intdir}\\vc70.pdb'] + [f'"{x}"' for x in files]))
        if subprocess.call([CL, '@' + rsp], cwd=pdir, env=env) != 0:
            sys.exit(f'compile failed: {name}')
    objs = [os.path.join(intdir, f) for f in os.listdir(intdir) if f.endswith('.obj')]
    lib = os.path.join(OUT, name + '.lib')
    if subprocess.call([LINK, '/lib', '/nologo', '/OUT:' + lib] + objs, env=env) != 0:
        sys.exit(f'lib failed: {name}')
    print(f'   -> {lib}')


if __name__ == '__main__':
    clean = '--clean' in sys.argv
    for n, p in projects():
        build(n, p, clean)
    print('Havok build OK')
