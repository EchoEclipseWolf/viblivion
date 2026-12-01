# ELF counterpart of LinkFixes.cpp's /ALTERNATENAME folds: maps each undefined symbol of the Linux link onto the
# twin LinkFixes names for it, as --defsym lines in src/Port/Posix/elf_aliases.rsp. Classes whose members fold
# get their vtable and typeinfo folded too (Itanium emits a vtable only with its key function).
#   python3 -I toolchain/tools/gen_elf_aliases.py build/linux    (after a link that failed on undefined symbols)
# Needs llvm-undname, llvm-nm and c++filt; the link command comes from ninja.
import glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, 'src', 'Port', 'Posix', 'elf_aliases.rsp')


def tool(*names):
    for n in names:
        if subprocess.run(['sh', '-c', 'command -v ' + n], capture_output=True).returncode == 0:
            return n
    sys.exit('missing ' + names[0])


def demangle(prog, syms):
    out = subprocess.run([prog], input='\n'.join(syms) + '\n', capture_output=True, text=True).stdout.splitlines()
    out = [l for l in out if l.strip() and not l.startswith('?')] if prog.startswith('llvm-undname') else out
    assert len(out) == len(syms), (prog, len(out), len(syms))
    return out


def split_name(s):
    """(qualified name, rest from the parameter list) of a demangled function, return type dropped."""
    depth = 0
    for i, c in enumerate(s):
        if c in '<':
            depth += 1
        elif c in '>':
            depth -= 1
        elif c == '(' and depth == 0 and i and not s[:i].endswith('operator'):
            head, j, d = s[:i], i - 1, 0
            while j >= 0:
                if head[j] == '>':
                    d += 1
                elif head[j] == '<':
                    d -= 1
                elif head[j] == ' ' and d == 0:
                    break
                j -= 1
            return head[j + 1:], s[i:]
    return s, ''


def norm(s, msvc):
    if msvc:
        s = re.sub(r'^(public|protected|private): ', '', s)
        s = re.sub(r'\b(virtual|static) ', '', s)
        s = s.replace('__cdecl', '').replace('__ptr64', '')
        s = re.sub(r'\b(class|struct|union|enum) ', '', s)
        s = s.replace('unsigned __int64', 'unsigned long long').replace('__int64', 'long long')
        name, rest = split_name(s.strip())
        s = name + rest
        s = s.replace('(void)', '()')
    return re.sub(r'\s+', '', s)


def owner(n):
    name = split_name(n)[0] if '(' in n else n
    depth = 0
    for i in range(len(name) - 1, 0, -1):
        c = name[i]
        if c == '>':
            depth += 1
        elif c == '<':
            depth -= 1
        elif c == ':' and name[i - 1] == ':' and depth == 0:
            return name[:i - 1]
    return ''


def main(bdir):
    undname, cxxfilt, nm = tool('llvm-undname', 'llvm-undname-18'), tool('c++filt'), tool('llvm-nm', 'llvm-nm-18')
    pairs = re.findall(r'alternatename:([^=]+)=([^"]+)"', open(os.path.join(ROOT, 'src', 'LinkFixes.cpp')).read())
    pairs = [p for p in pairs if 'PEA' in p[0] or 'QEAA' in p[0] or 'UEAA' in p[0] or 'MEAA' in p[0]]   # x64
    dem = demangle(undname, [p[0] for p in pairs] + [p[1] for p in pairs])
    fold = {norm(dem[i], True): norm(dem[i + len(pairs)], True) for i in range(len(pairs))}
    cls = {}
    for a, b in fold.items():
        cls.setdefault(owner(a), owner(b))
    # Undefined symbols: rerun the failed link with mangled names.
    cmd = subprocess.run(['ninja', '-C', bdir, '-t', 'commands', 'Oblivion'], capture_output=True, text=True).stdout
    link = [l for l in cmd.splitlines() if ' -o Oblivion' in l][-1]
    link = re.sub(r'-Wl,@\S*elf_aliases\.rsp', '', link)   # the aliases being regenerated
    link = link.replace(' -o Oblivion', ' -Wl,--no-demangle -Wl,--error-limit=0 -o Oblivion', 1)
    r = subprocess.run(link, shell=True, cwd=bdir, capture_output=True, text=True)
    undef = sorted(set(re.findall(r'undefined symbol: (\S+)', r.stderr)))
    files = glob.glob(os.path.join(bdir, '*.a')) + glob.glob(os.path.join(bdir, 'CMakeFiles', 'Oblivion.dir', '**', '*.o'),
                                                             recursive=True)
    defined = set()
    for f in files:
        out = subprocess.run([nm, '--defined-only', '--format=just-symbols', f], capture_output=True, text=True).stdout
        defined.update(l.strip() for l in out.splitlines() if l.strip() and not l.endswith(':'))
    defined = sorted(defined)
    defset = set(defined)
    bynorm = dict(zip((norm(d, False) for d in demangle(cxxfilt, defined)), defined))
    lines, missing = [], []
    for u, d in zip(undef, demangle(cxxfilt, undef)):
        n = norm(d, False)
        target = None
        m = re.match(r'^(vtablefor|typeinfofor|typeinfonamefor)(.*)$', n)
        if m and m.group(2) in cls:
            target = bynorm.get(m.group(1) + cls[m.group(2)])
        elif n in fold:
            target = bynorm.get(fold[n])
        if not target:   # complete-object ctor/dtor of a class without virtual bases: the base-object one is it
            for a, b in (('C1E', 'C2E'), ('D1E', 'D2E')):
                if a in u and u.replace(a, b, 1) in defset:
                    target = u.replace(a, b, 1)
        if target:
            lines.append('--defsym=%s=%s' % (u, target))
        else:
            missing.append(d)
    open(OUT, 'w').write('\n'.join(lines) + '\n')
    print('%d aliases written to %s; %d undefined without a fold:' % (len(lines), os.path.relpath(OUT, ROOT), len(missing)))
    for d in missing:
        print('  ' + d)


if __name__ == '__main__':
    main(os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'build', 'linux')))
