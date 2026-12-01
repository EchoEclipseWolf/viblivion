# x64 port: wraps file-scope explicit std:: instantiations (they place STL code at retail addresses and name
# VS2005-only internals) in #ifndef _WIN64.
# usage: python -I wrap_std_instantiations.py <file.cpp> [...]
import re, sys

STMT = re.compile(r'^template\s+(?!<)[^;{]*?std::[^;{]*;', re.M | re.S)

for path in sys.argv[1:]:
    s = open(path, newline='').read()
    nl = '\r\n' if '\r\n' in s else '\n'
    out, pos, n = [], 0, 0
    for m in STMT.finditer(s):
        before = s[max(0, m.start() - 40):m.start()]
        if '#ifndef _WIN64' in before:   # already wrapped
            continue
        out.append(s[pos:m.start()])
        out.append('#ifndef _WIN64' + nl + m.group(0) + nl + '#endif')
        pos, n = m.end(), n + 1
    out.append(s[pos:])
    open(path, 'w', newline='').write(''.join(out))
    print(f'{path}: wrapped {n}')
