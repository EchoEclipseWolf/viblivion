# Resolve RHIProfile.txt (RHI_PROFILE=1 sampling profile) against the linker map.
# usage: python -I rhi_profile.py RHIProfile.txt build\x64\Oblivion.map [top]
import bisect, re, sys, collections
prof, mapf = sys.argv[1], sys.argv[2]
top = int(sys.argv[3]) if len(sys.argv) > 3 else 40
syms = []
for l in open(mapf, errors='replace'):
    m = re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{16})\s', l)
    if m:
        syms.append((int(m.group(2), 16) - 0x140000000, m.group(1)))
syms.sort()
addrs = [s[0] for s in syms]
total = 0
byfn = collections.Counter()
for l in open(prof):
    if l.startswith('samples'):
        total = int(l.split()[1])
        continue
    if l.startswith('module'):
        name, n = l[7:].rsplit(' ', 1)
        byfn['[' + name + ']'] += int(n)
        continue
    a, n = l.split()
    a, n = int(a, 16), int(n)
    if a & 0x8000000000000000:
        byfn['<outside exe>'] += n
        continue
    i = bisect.bisect_right(addrs, a) - 1
    byfn[syms[i][1] if i >= 0 else '?'] += n
print('samples', total)
for name, n in byfn.most_common(top):
    print(f'{100.0 * n / max(total, 1):6.2f}%  {name[:150]}')
