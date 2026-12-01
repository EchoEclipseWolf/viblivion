# Finds a defined twin for each unresolved symbol by comparing *demangled* signatures after
# normalising away differences that don't change machine code (pointee types, access level,
# enum-vs-uint keys, map item pointer spellings).
# usage: python -I alias2.py <defs.txt> <unresolved.txt> <out_aliases.txt> <out_missing.txt>
import ctypes, re, sys
dbghelp = ctypes.WinDLL('dbghelp')
def und(s):
    buf = ctypes.create_string_buffer(4096)
    n = dbghelp.UnDecorateSymbolName(s.encode(), buf, 4096, 0)
    return buf.value.decode() if n else s

defs_path, unres_path, out_alias, out_missing = sys.argv[1:5]
defs = [d for d in open(defs_path).read().split() if d.startswith('?')]
unres = [u for u in open(unres_path).read().split() if u]

def strip_templ(s, name):
    """Replace name<...> (balanced) with name<>."""
    out, i = '', 0
    while True:
        j = s.find(name + '<', i)
        if j < 0: return out + s[i:]
        out += s[i:j] + name + '<>'
        k, depth = j + len(name), 0
        while k < len(s):
            if s[k] == '<': depth += 1
            elif s[k] == '>':
                depth -= 1
                if depth == 0: break
            k += 1
        i = k + 1

def norm(sig, method):
    s = re.sub(r'^(public|protected|private): ', '', sig)
    s = s.replace('virtual ', '').replace('__thiscall ', '')
    s = re.sub(r'\benum [\w:]+', 'unsigned int', s)
    for t in ('NiTMapItem', 'NiPointer'):
        s = strip_templ(s, t)
    s = s.replace('NiPointer<>', 'NP')
    # allocator only matters for the functions that allocate/free items
    if method not in ('NewItem', 'DeleteItem') and 'NiTMapBase<' in s:
        s = strip_templ(strip_templ(s, 'DFALL'), 'NiTPointerAllocator').replace('DFALL<>', 'ALLOC').replace('NiTPointerAllocator<>', 'ALLOC')
    # any data pointer (class/struct/void/item) -> P ; keep char pointers distinct
    s = re.sub(r'\b(?:class|struct) [\w:]+(?:<>)? \*', 'P*', s)
    s = re.sub(r'\b(?:class|struct) BSSimpleList<[^<>]*> \*', 'P*', s)
    s = s.replace('void *', 'P*').replace('NiTMapItem<> *', 'P*').replace('Item *', 'P*')
    s = re.sub(r'\bP\* const &', 'P*const&', s)
    s = re.sub(r'\s+', ' ', s)
    return s

def method_of(sig):
    m = re.search(r'::~?(\w+)\(', sig)
    return m.group(1) if m else ''

index = {}
for d in defs:
    sig = und(d)
    index.setdefault(norm(sig, method_of(sig)), []).append(d)

found, missing = {}, []
for u in unres:
    sig = und(u)
    c = [d for d in index.get(norm(sig, method_of(sig)), []) if d != u]
    if c:
        found[u] = sorted(c, key=len)[0]
    else:
        missing.append(sig)
with open(out_alias, 'w') as f:
    for u, d in found.items():
        f.write(f'{u}={d}\n')
with open(out_missing, 'w') as f:
    f.write('\n'.join(missing) + '\n')
print(len(found), 'aliased,', len(missing), 'missing')
for u, d in found.items():
    print('  ', und(u), '\n      ->', und(d))
