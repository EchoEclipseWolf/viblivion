# Appends /ALTERNATENAME pragmas to src\LinkFixes.cpp (replacing any previously generated block):
#   x86 (VS2005) names from aliases.txt, aliases2.txt, manual_aliases.txt  -> under #ifndef _WIN64
#   x64 (VS2022) names from aliases_x64.txt (alias_x64.py)                 -> under #else
# usage: python -I gen_linkfixes.py
import os

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
cpp = os.path.join(ROOT, 'src', 'LinkFixes.cpp')
MARK = '// GENERATED BELOW - do not edit by hand.\n'


def load(names):
    aliases = {}
    for name in names:
        path = os.path.join(HERE, name)
        if not os.path.exists(path):
            continue
        for line in open(path):
            line = line.strip()
            if line:
                src, dst = line.split('=', 1)
                aliases.setdefault(src, dst)
    return aliases


def pragmas(aliases):
    return ''.join(f'#pragma comment(linker, "/alternatename:{s}={d}")\n' for s, d in sorted(aliases.items()))


x86 = load(('aliases.txt', 'aliases2.txt', 'manual_aliases.txt'))
x64 = load(('aliases_x64.txt',))
text = open(cpp).read()
text = text[:text.index(MARK) + len(MARK)]
text += '#ifndef _WIN64\n' + pragmas(x86) + '#else\n' + pragmas(x64) + '#endif\n'
open(cpp, 'w', newline='\r\n').write(text.replace('\r\n', '\n'))
print(len(x86), 'x86 and', len(x64), 'x64 aliases written')
