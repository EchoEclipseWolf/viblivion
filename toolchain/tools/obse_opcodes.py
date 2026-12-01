# Counts the OBSE script commands (opcodes >= 0x1400) used by the compiled scripts in a folder of plugins.
#   python -I toolchain/tools/obse_opcodes.py --data <Oblivion Data dir> --xobse <xOBSE dir> [--top N]
# Opcodes follow CommandTable::Init registration order; stubs are the commands in src/OBSE/stubs/Unported_*.cpp.
import argparse, collections, os, re, struct, sys, zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import obse_gen

START = 0x1400
SCRIPT_RECS = {b'SCPT', b'QUST', b'INFO', b'PACK'}
SCRIPT_GROUPS = SCRIPT_RECS | {b'DIAL'}
EXPR_PARSE = {'Cmd_Expression_Parse', 'Cmd_Let_Parse', 'Cmd_BeginLoop_Parse', 'Cmd_Call_Parse', 'Cmd_Function_Parse'}


def opcode_table(xobse):
    """List of (symbol, name) indexed by opcode - 0x1400, plus symbol -> parse routine."""
    src = os.path.join(xobse, 'obse', 'obse')
    text = obse_gen.strip_comments(open(os.path.join(src, 'CommandTable.cpp'), encoding='latin-1').read())
    body = text[text.find('void CommandTable::Init'):text.find('void CommandTable::Read')]
    body = obse_gen.preprocess(body)
    body = body[body.find('PadTo(kObseOpCodeStart)'):]
    defs = {}
    for f in sorted(os.listdir(src)):
        if f.endswith(('.cpp', '.h')):
            defs.update(obse_gen.parse_defs(os.path.join(src, f))[1])
    table = []
    for m in re.finditer(r'g_scriptCommands\.Add\(\s*&(\w+)|ADD_CMD(?:_RET)?\s*\(\s*(\w+)|ImportConsoleCommand\(\s*"(\w+)"', body):
        if m.group(3):
            table.append(('con', 'con_' + m.group(3)))
            continue
        sym = m.group(1) or 'kCommandInfo_' + m.group(2)
        name = defs.get(sym, {}).get('name', '').strip('"') or sym.replace('kCommandInfo_', '')
        table.append((sym, name))
    parse = {k: v['parse'] for k, v in defs.items()}
    return table, parse


def stub_symbols(root):
    d = os.path.join(root, 'src', 'OBSE', 'stubs')
    syms = set()
    for f in os.listdir(d):
        if f.startswith('Unported_') and f.endswith('.cpp'):
            syms.update(re.findall(r'CommandInfo\s+(kCommandInfo_\w+)\s*=\s*\{', open(os.path.join(d, f), encoding='latin-1').read()))
    return syms


def subrecords(data):
    i, big = 0, None
    while i + 6 <= len(data):
        typ, size = data[i:i + 4], struct.unpack_from('<H', data, i + 4)[0]
        i += 6
        if typ == b'XXXX':
            big = struct.unpack_from('<I', data, i)[0]
            i += size
            continue
        if big is not None:
            size, big = big, None
        yield typ, data[i:i + size]
        i += size


def scda_buffers(buf, start, end, top=True):
    """Yields SCDA subrecord data from script-bearing records in buf[start:end] (20-byte record and group headers)."""
    i = start
    while i + 20 <= end:
        typ, size = buf[i:i + 4], struct.unpack_from('<I', buf, i + 4)[0]
        if typ == b'GRUP':
            label, gtype = buf[i + 8:i + 12], struct.unpack_from('<I', buf, i + 12)[0]
            if size < 20:
                return
            if not (top and gtype == 0 and label not in SCRIPT_GROUPS):
                yield from scda_buffers(buf, i + 20, i + size, False)
            i += size
            continue
        flags = struct.unpack_from('<I', buf, i + 8)[0]
        body = buf[i + 20:i + 20 + size]
        i += 20 + size
        if typ not in SCRIPT_RECS:
            continue
        if flags & 0x00040000:
            try:
                body = zlib.decompress(body[4:])
            except zlib.error:
                continue
        for st, sd in subrecords(body):
            if st == b'SCDA':
                yield sd


def scan_expr(d, lo, hi, obse_hi):
    """Command tokens inside expression data: vanilla 'X' op len, or OBSE 'X' refIdx op (op < obse_hi)."""
    out, j = [], 0
    while j + 5 <= len(d):
        if d[j] == 0x58:
            a, b = struct.unpack_from('<HH', d, j + 1)
            if 0x1000 <= a < hi and j + 5 + b <= len(d):
                if a >= lo:
                    out.append(a)
                j += 5 + b  # skip the call's params
                continue
            if lo <= b < obse_hi and a < 0x100:
                out.append(b)
                j += 5
                continue
        j += 1
    return out


def script_opcodes(d, expr_ops, end):
    """Top-level line opcodes plus command tokens in set/if/elseif and OBSE expression lines."""
    out, i = [], 0
    while i + 4 <= len(d):
        op, ln = struct.unpack_from('<HH', d, i)
        if op == 0x1C:
            if i + 8 > len(d):
                break
            op, ln = struct.unpack_from('<HH', d, i + 4)
            i += 4
        data = d[i + 4:i + 4 + ln]
        if len(data) < ln:
            break
        out.append(op)
        if op in (0x15, 0x16, 0x18) or op in expr_ops:
            out += scan_expr(data, START, 0x10000, end)
        i += 4 + ln
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--data', required=True)
    ap.add_argument('--xobse', required=True)
    ap.add_argument('--top', type=int, default=60)
    a = ap.parse_args()
    table, parse = opcode_table(a.xobse)
    stubs = stub_symbols(obse_gen.ROOT)
    end = START + len(table)
    expr_ops = {START + k for k, (sym, _) in enumerate(table) if parse.get(sym) in EXPR_PARSE}
    byname = {n: START + k for k, (_, n) in enumerate(table)}
    print('%d OBSE opcodes 0x%X-0x%X; GetOBSEVersion=0x%X, Let=0x%X, ForEach=0x%X'
          % (len(table), START, end - 1, byname.get('GetOBSEVersion', 0), byname.get('Let', 0), byname.get('ForEach', 0)))
    uses, plugins = collections.Counter(), collections.defaultdict(set)
    files = sorted(f for f in os.listdir(a.data) if f.lower().endswith(('.esp', '.esm')))
    nscripts = 0
    for f in files:
        buf = open(os.path.join(a.data, f), 'rb').read()
        for sd in scda_buffers(buf, 0, len(buf)):
            nscripts += 1
            for op in script_opcodes(sd, expr_ops, end):
                if op >= START:
                    uses[op] += 1
                    plugins[op].add(f)
    obse = {op: n for op, n in uses.items() if op < end}
    print('%d plugins, %d compiled scripts, %d OBSE command uses, %d distinct commands'
          % (len(files), nscripts, sum(obse.values()), len(obse)))

    def status(sym):
        return 'console' if sym == 'con' else 'pad' if sym == 'kPaddingCommand' else 'stub' if sym in stubs else 'ported'
    print('\n%-7s %-34s %7s %4s  %s' % ('opcode', 'name', 'uses', 'esps', 'status'))
    for op, n in sorted(obse.items(), key=lambda x: (-x[1], x[0]))[:a.top]:
        sym, name = table[op - START]
        print('0x%04X  %-34s %7d %4d  %s' % (op, name, n, len(plugins[op]), status(sym)))
    allst = collections.Counter(status(table[op - START][0]) for op in obse)
    print('\nall distinct used: ' + ', '.join('%s %d' % kv for kv in sorted(allst.items())))
    groups = collections.defaultdict(list)
    for op in uses:
        if op >= end:
            groups[op & ~0xFF].append(op)
    print('\nabove the OBSE table (plugin commands), by 0x100 block: block  distinct  uses  esps')
    for base in sorted(groups):
        ops = groups[base]
        esps = set().union(*(plugins[o] for o in ops))
        print('0x%04X  %4d %7d %4d  %s' % (base, len(ops), sum(uses[o] for o in ops), len(esps),
                                          ', '.join(sorted(esps))[:90]))


if __name__ == '__main__':
    main()
