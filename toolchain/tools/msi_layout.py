# usage: python msi_layout.py <msi> <extracted_cab_dir> <outdir>
import msilib, sys, os, shutil
msi, cabdir, out = sys.argv[1:4]
db = msilib.OpenDatabase(msi, msilib.MSIDBOPEN_READONLY)
def rows(q, n):
    v = db.OpenView(q); v.Execute(None); r = []
    while True:
        rec = v.Fetch()
        if rec is None: break
        r.append([rec.GetString(i+1) for i in range(n)])
    v.Close(); return r
def longname(s):
    s = s.split('|')[-1]
    return s
dirs = {d: (p, longname(dd.split(':')[-1] if ':' in dd else dd)) for d, p, dd in rows("SELECT Directory, Directory_Parent, DefaultDir FROM Directory", 3)}
cache = {}
def dpath(d):
    if d in cache: return cache[d]
    p, name = dirs[d]
    if not p or p == d: r = ''
    else:
        r = dpath(p)
        if name != '.': r = os.path.join(r, name)
    cache[d] = r; return r
comp = {c: d for c, d in rows("SELECT Component, Directory_ FROM Component", 2)}
n = miss = 0
for key, c, fname in rows("SELECT File, Component_, FileName FROM File", 3):
    src = os.path.join(cabdir, key)
    if not os.path.exists(src): miss += 1; continue
    dst = os.path.join(out, dpath(comp[c]), longname(fname))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    shutil.copy2(src, dst); n += 1
print("placed", n, "missing", miss)
