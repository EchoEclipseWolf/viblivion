# x64 /ALTERNATENAME folds for LinkFixes.cpp: pairs each unresolved external in build\x64\link.log with a defined
# .obj symbol whose demangled signature matches under alias2.py's rules plus x64 tokens.
# Writes toolchain\tools\aliases_x64.txt (src=dst) and missing_x64.txt.
# usage: python -I alias_x64.py
import ctypes, glob, json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, 'build', 'x64')
sys.path.insert(0, HERE)
dbghelp = ctypes.WinDLL('dbghelp')


def und(s):
    buf = ctypes.create_string_buffer(4096)
    return buf.value.decode() if dbghelp.UnDecorateSymbolName(s.encode(), buf, 4096, 0) else s


def strip_templ(s, name):
    out, i = '', 0
    while True:
        j = s.find(name + '<', i)
        if j < 0:
            return out + s[i:]
        out += s[i:j] + name + '<>'
        k, depth = j + len(name), 0
        while k < len(s):
            if s[k] == '<':
                depth += 1
            elif s[k] == '>':
                depth -= 1
                if depth == 0:
                    break
            k += 1
        i = k + 1


def method_of(sig):
    m = re.search(r'::~?(\w+)\(', sig)
    return m.group(1) if m else ''


def norm(sig, method):
    s = sig.replace(' __ptr64', '').replace('__cdecl ', '').replace('__thiscall ', '')
    s = re.sub(r'^(public|protected|private): ', '', s).replace('virtual ', '')
    s = re.sub(r'\benum [\w:]+', 'unsigned int', s)
    for t in ('NiTMapItem', 'NiPointer'):
        s = strip_templ(s, t)
    s = s.replace('NiPointer<>', 'NP')
    if method not in ('NewItem', 'DeleteItem') and 'NiTMapBase<' in s:
        s = strip_templ(strip_templ(s, 'DFALL'), 'NiTPointerAllocator').replace('DFALL<>', 'ALLOC').replace('NiTPointerAllocator<>', 'ALLOC')
    s = re.sub(r'\b(?:class|struct|union) [\w:]+(?:<>)? \*', 'P*', s)
    s = re.sub(r'\b(?:class|struct) BSSimpleList<[^<>]*> \*', 'P*', s)
    s = s.replace('void *', 'P*').replace('NiTMapItem<> *', 'P*').replace('Item *', 'P*')
    s = re.sub(r'\bP\* const &', 'P*const&', s)
    return re.sub(r'\s+', ' ', s)


def main():
    env = json.load(open(os.path.join(OUT, 'env.json')))
    dumpbin = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'dumpbin.exe')
    log = open(os.path.join(OUT, 'link.log'), errors='replace').read()
    unres = sorted(set(re.findall(r'unresolved external symbol (?:"[^"]*" )?\((\?[^)]+)\)', log)))
    defs = set()
    objs = glob.glob(os.path.join(OUT, '*', 'obj', '*.obj'))
    for i in range(0, len(objs), 60):
        out = subprocess.run([dumpbin, '/nologo', '/symbols'] + objs[i:i + 60], capture_output=True, text=True,
                             errors='replace', env=env).stdout
        for line in out.splitlines():
            if ' SECT' in line and 'External' in line and '| ' in line:
                defs.add(line.split('| ', 1)[1].split(' ', 1)[0])
    index = {}
    for d in defs:
        if d.startswith('?'):
            sig = und(d)
            index.setdefault(norm(sig, method_of(sig)), []).append(d)
    found, missing = {}, []
    for u in unres:
        sig = und(u)
        cand = [d for d in index.get(norm(sig, method_of(sig)), []) if d != u]
        if cand:
            found[u] = sorted(cand, key=len)[0]
        else:
            missing.append((u, sig))
    # Manual folds as in manual_aliases.txt, checked for x64: (unresolved regex, target substring). These LockFreeMap
    # members ignore the key/value type (see ModelLoader.cpp); the EffectSetting map is a 32-bit-key pointer map.
    MANUAL = [
        (r'LockFreeMap<.*>::AllocateInterface\(', 'LockFreeMap<char const * __ptr64,class Model * __ptr64>::AllocateInterface('),
        (r'LockFreeMap<__int64,.*>::IncrementCount\(', 'LockFreeMap<char const * __ptr64,class Model * __ptr64>::IncrementCount('),
        (r'LockFreeMap<__int64,.*>::DecrementCount\(', 'LockFreeMap<char const * __ptr64,class Model * __ptr64>::DecrementCount('),
        (r'LockFreeMap<class TESObjectREFR \* __ptr64,class BSTreeNode \* __ptr64>::RemoveAll\(', 'LockFreeMap<char const * __ptr64,class Model * __ptr64>::RemoveAll('),
        (r'hkGenericConstraintCinfo::GetViewerStrings\(', 'hkConstraintCinfo::GetViewerStrings('),
        (r'NiTMapBase<.*BSSimpleList<unsigned int> \* __ptr64>::SetAt\(', 'NiTMapBase<class NiTPointerAllocator<unsigned int>,unsigned int,class NiVBSet * __ptr64>::SetAt('),
        (r'NiTMap<enum MagicSystem::EffectID,.*>::NewItem\(', 'NiTMap<unsigned int,class NiTSimpleList<struct ExpiredCellData * __ptr64> * __ptr64>::NewItem('),
        (r'NiTMap<enum MagicSystem::EffectID,.*>::DeleteItem\(', 'NiTMap<unsigned int,class NiTSimpleList<struct ExpiredCellData * __ptr64> * __ptr64>::DeleteItem('),
    ]
    demangled = {d: und(d) for d in defs if d.startswith('?')}
    still = []
    for u, sig in missing:
        target = None
        for pat, want in MANUAL:
            if re.search(pat, sig):
                target = next((d for d, ds in demangled.items() if want in ds), None)
                break
        if target:
            found[u] = target
        else:
            still.append((u, sig))
    missing = still
    with open(os.path.join(HERE, 'aliases_x64.txt'), 'w') as f:
        f.writelines(f'{u}={d}\n' for u, d in found.items())
    with open(os.path.join(HERE, 'missing_x64.txt'), 'w') as f:
        f.writelines(f'{u}\n    {s}\n' for u, s in missing)
    print(f'{len(unres)} unresolved C++ symbols: {len(found)} aliased, {len(missing)} missing ({len(defs)} defs scanned)')


if __name__ == '__main__':
    main()
