# Minimal D3D9 shader assembler for translator test cases (the instructions fxc never emits for the game).
#   python -I dxasm.py in.asm out.bin        (or: dxasm.py --all tests_dir out_dir)
# Syntax: D3D9 assembly ("vs_1_1", "dcl_texcoord0 v1", "mad_sat r0.xyz, -r1_bx2.w, c[a0.x + 3], 1-v0",
# "(!p0.x) mov r0, c1", "+mov r0.a, t0", "setp_gt p0, r0, c0", "texldp r0, t0, s0", "def c0, 1, 2, 3, 4").
# Comments start with ';' or '//'.
import os
import re
import struct
import sys

OPS = ['nop', 'mov', 'add', 'sub', 'mad', 'mul', 'rcp', 'rsq', 'dp3', 'dp4', 'min', 'max', 'slt', 'sge', 'exp', 'log',
       'lit', 'dst', 'lrp', 'frc', 'm4x4', 'm4x3', 'm3x4', 'm3x3', 'm3x2', 'call', 'callnz', 'loop', 'ret', 'endloop',
       'label', 'dcl', 'pow', 'crs', 'sgn', 'abs', 'nrm', 'sincos', 'rep', 'endrep', 'if', 'ifc', 'else', 'endif',
       'break', 'breakc', 'mova', 'defb', 'defi'] + [None] * 15 + [
       'texcoord', 'texkill', 'tex', 'texbem', 'texbeml', 'texreg2ar', 'texreg2gb', 'texm3x2pad', 'texm3x2tex',
       'texm3x3pad', 'texm3x3tex', None, 'texm3x3spec', 'texm3x3vspec', 'expp', 'logp', 'cnd', 'def', 'texreg2rgb',
       'texdp3tex', 'texm3x2depth', 'texdp3', 'texm3x3', 'texdepth', 'cmp', 'bem', 'dp2add', 'dsx', 'dsy', 'texldd',
       'setp', 'texldl', 'breakp']
OPCODE = {n: i for i, n in enumerate(OPS) if n}
OPCODE.update({'texld': OPCODE['tex'], 'texldp': OPCODE['tex'], 'texldb': OPCODE['tex'], 'texcrd': OPCODE['texcoord'],
               'phase': 0xFFFD})
CMP = {'gt': 1, 'eq': 2, 'ge': 3, 'lt': 4, 'ne': 5, 'le': 6}
USAGE = ['position', 'blendweight', 'blendindices', 'normal', 'psize', 'texcoord', 'tangent', 'binormal',
         'tessfactor', 'positiont', 'color', 'fog', 'depth', 'sample']
TEXTYPE = {'2d': 2, 'cube': 3, 'volume': 4}
SHIFT = {'x2': 1, 'x4': 2, 'x8': 3, 'd2': 15, 'd4': 14, 'd8': 13}
SRCMOD = {'bias': 2, 'bx2': 4, 'x2': 7, 'dz': 9, 'db': 9, 'dw': 10, 'da': 10, 'abs': 11}
COMP = {'x': 0, 'y': 1, 'z': 2, 'w': 3, 'r': 0, 'g': 1, 'b': 2, 'a': 3}


def reg_type(name, pixel, major):
    fixed = {'oPos': (4, 0), 'oFog': (4, 1), 'oPts': (4, 2), 'oDepth': (9, 0), 'aL': (15, 0), 'vPos': (17, 0),
             'vFace': (17, 1)}
    if name in fixed:
        return fixed[name]
    m = re.match(r'([a-zA-Z]+)(\d*)$', name)
    p, n = m.group(1), int(m.group(2) or 0)
    t = {'r': 0, 'v': 1, 'c': 2, 'a': 3, 't': 3, 'oD': 5, 'oT': 6, 'o': 6, 'i': 7, 'oC': 8, 's': 10, 'b': 14,
         'l': 18, 'p': 19}[p]
    return t, n


def reg_token(t, n):
    return 0x80000000 | ((t & 7) << 28) | ((t & 0x18) << 8) | n


def parse_reg(text, pixel, major):
    # name[index][rel] -> (type, num, rel)
    m = re.match(r'([a-zA-Z]+\d*)(?:\[([^\]]+)\])?$', text)
    if not m:
        raise ValueError('bad register ' + text)
    t, n = reg_type(m.group(1), pixel, major)
    rel = None
    if m.group(2):
        parts = [x.strip() for x in m.group(2).split('+')]
        r = [x for x in parts if not x.isdigit()]
        n += sum(int(x) for x in parts if x.isdigit())
        rm = re.match(r'(a0|aL)(?:\.([xyzw]))?$', r[0])
        rel = (reg_type(rm.group(1), pixel, major), COMP[rm.group(2) or 'x'])
    return t, n, rel


def swizzle_bits(s):
    if not s:
        return 0xE4
    c = [COMP[ch] for ch in s]
    c += [c[-1]] * (4 - len(c))
    return c[0] | c[1] << 2 | c[2] << 4 | c[3] << 6


def src_tokens(text, pixel, major):
    text = text.strip()
    mod = 0
    if text.startswith('-'):
        mod, text = 1, text[1:]
    if text.startswith('1-'):
        mod, text = 6, text[2:]
    if text.startswith('!'):
        mod, text = 13, text[1:]
    sw = ''
    m = re.match(r'(.*?)(?:\.([xyzwrgba]{1,4}))?$', text)
    text, sw = m.group(1), m.group(2) or ''
    m = re.match(r'(.*?)_(bias|bx2|x2|dz|db|dw|da|abs)$', text)
    if m:
        text, sm = m.group(1), SRCMOD[m.group(2)]
        mod = sm + 1 if mod == 1 and sm in (2, 4, 7, 11) else sm
    t, n, rel = parse_reg(text, pixel, major)
    tok = reg_token(t, n) | swizzle_bits(sw) << 16 | mod << 24
    out = [tok]
    if rel:
        tok |= 1 << 13
        out[0] = tok
        if major >= 2:
            (rt, rn), comp = rel
            out.append(reg_token(rt, rn) | (comp * 0x55) << 16)
    return out


def dst_tokens(text, pixel, major, sat=0, shift=0, centroid=0):
    text = text.strip()
    mask = 0xF
    m = re.match(r'(.*?)(?:\.([xyzwrgba]{1,4}))?$', text)
    text = m.group(1)
    if m.group(2):
        mask = 0
        for ch in m.group(2):
            mask |= 1 << COMP[ch]
    t, n, rel = parse_reg(text, pixel, major)
    tok = reg_token(t, n) | mask << 16 | sat << 20 | centroid << 22 | shift << 24
    out = [tok]
    if rel:
        out[0] |= 1 << 13
        if major >= 3:
            (rt, rn), comp = rel
            out.append(reg_token(rt, rn) | (comp * 0x55) << 16)
    return out


def split_operands(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '[':
            depth += 1
        elif ch == ']':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return [x.strip() for x in out]


def assemble(src):
    words, pixel, major, minor = [], False, 0, 0
    for raw in src.splitlines():
        line = re.split(r';|//', raw)[0].strip()
        if not line:
            continue
        m = re.match(r'(vs|ps)_(\d)_(\d|x|sw)$', line)
        if m:
            pixel, major = m.group(1) == 'ps', int(m.group(2))
            minor = 1 if m.group(3) == 'x' else int(m.group(3)) if m.group(3).isdigit() else 0
            words.append((0xFFFF0000 if pixel else 0xFFFE0000) | major << 8 | minor)
            continue
        coissue = line.startswith('+')
        line = line.lstrip('+').strip()
        pred = None
        m = re.match(r'\((!?p0(?:\.[xyzw]{1,4})?)\)\s*(.*)$', line)
        if m:
            pred, line = m.group(1), m.group(2)
        parts = line.split(None, 1)
        mnem, ops = parts[0], split_operands(parts[1]) if len(parts) > 1 else []
        names = mnem.split('_')
        base, mods = names[0], names[1:]
        control, sat, shift, centroid = 0, 0, 0, 0
        body = []
        if base == 'dcl':
            dcl, textype = 0, 0
            for md in mods:
                um = re.match(r'([a-z]+?)(\d*)$', md)
                if md in TEXTYPE:
                    textype = TEXTYPE[md]
                elif md == 'centroid':
                    centroid = 1
                elif um and um.group(1) in USAGE:
                    dcl = USAGE.index(um.group(1)) | int(um.group(2) or 0) << 16
            body = [0x80000000 | dcl | textype << 27] + dst_tokens(ops[0], pixel, major, centroid=centroid)
        elif base in ('def', 'defi', 'defb'):
            body = dst_tokens(ops[0], pixel, major)
            for v in ops[1:]:
                if base == 'def':
                    body.append(struct.unpack('<I', struct.pack('<f', float(v)))[0])
                elif base == 'defi':
                    body.append(int(v) & 0xFFFFFFFF)
                else:
                    body.append(1 if v == 'true' else 0)
        else:
            for md in mods:
                if md in CMP:
                    control = CMP[md]
                elif md == 'sat':
                    sat = 1
                elif md in SHIFT:
                    shift = SHIFT[md]
                elif md == 'pp':
                    pass
                else:
                    raise ValueError('unknown modifier ' + md)
            if base == 'texldp':
                control = 1
            elif base == 'texldb':
                control = 2
            op = OPCODE[base]
            src_only = base in ('if', 'ifc', 'rep', 'loop', 'breakc', 'breakp')
            label_dst = base in ('call', 'callnz', 'label')
            for k, o in enumerate(ops):
                if k == 0 and not src_only:
                    body += [reg_token(*reg_type(o, pixel, major))] if label_dst else \
                        dst_tokens(o, pixel, major, sat, shift)
                    if pred:
                        body += src_tokens(pred, pixel, major)
                else:
                    body += src_tokens(o, pixel, major)
        op = OPCODE[base]
        tok = op | control << 16 | (len(body) << 24 if major >= 2 else 0)
        if pred:
            tok |= 1 << 28
        if coissue:
            tok |= 1 << 30
        words.append(tok)
        words += body
    words.append(0x0000FFFF)
    return struct.pack('<%dI' % len(words), *words)


def main():
    if sys.argv[1] == '--all':
        src_dir, out_dir = sys.argv[2], sys.argv[3]
        os.makedirs(out_dir, exist_ok=True)
        for f in sorted(os.listdir(src_dir)):
            if f.endswith('.asm'):
                data = assemble(open(os.path.join(src_dir, f)).read())
                open(os.path.join(out_dir, f[:-4] + '.bin'), 'wb').write(data)
        return
    open(sys.argv[2], 'wb').write(assemble(open(sys.argv[1]).read()))


if __name__ == '__main__':
    main()
