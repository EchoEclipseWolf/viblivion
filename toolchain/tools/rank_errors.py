# Ranks x64 compile errors by source location across build\x64\*\log\*.log (how many units each one breaks).
# usage: python -I toolchain\tools\rank_errors.py [N]
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
N = int(sys.argv[1]) if len(sys.argv) > 1 else 30
counts = collections.Counter()
sample = {}
for log in glob.glob(os.path.join(ROOT, 'build', 'x64', '*', 'log', '*.log')):
    seen = set()
    for line in open(log, encoding='utf-8', errors='replace'):
        m = re.match(r'(.+?)\((\d+)\): (?:fatal )?error (C\d+): (.*)', line.strip())
        if not m:
            continue
        path = os.path.normpath(m.group(1))
        try:
            path = os.path.relpath(path, ROOT)
        except ValueError:
            pass
        loc = (path, int(m.group(2)), m.group(3))
        if loc not in seen:
            seen.add(loc)
            counts[loc] += 1
            sample.setdefault(loc, m.group(4)[:120])
for (f, l, code), n in counts.most_common(N):
    print(f'{n:5d} {code} {f}:{l}  {sample[(f, l, code)]}')
