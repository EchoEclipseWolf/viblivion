import re, sys
S = sys.argv[1]
defs = set(open(S + '/defs.txt').read().split())
unres = open(S + '/unres.txt').read().split()
PTR = re.compile(r'P[AB](?:[VU](?:[A-Za-z_][A-Za-z0-9_]*@)+@|X)')
norm = lambda s: PTR.sub('P#', s)
index = {}
for d in defs:
    if d.startswith('?'): index.setdefault(norm(d), []).append(d)
found, missing = {}, []
for u in unres:
    c = [d for d in index.get(norm(u), []) if d != u]
    if c:
        c.sort(key=lambda d: (0 if 'PAX' in d else 1, len(d)))
        found[u] = c[0]
    else:
        missing.append(u)
open(S + '/aliases.txt', 'w').write(''.join(f'{u}={d}\n' for u, d in found.items()))
open(S + '/still_missing.txt', 'w').write('\n'.join(missing) + '\n')
print(len(found), 'aliased,', len(missing), 'still missing')
