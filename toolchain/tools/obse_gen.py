# Generates the OBSE command stubs and the extern list from an xOBSE checkout (github.com/llde/xOBSE).
#   python -I toolchain/tools/obse_gen.py --xobse <xOBSE dir>
# Every command CommandTable::Init registers keeps its opcode, name, params and parse routine. Commands not yet
# defined in src/OBSE/*.cpp get a stub in src/OBSE/stubs/Unported_<file>.cpp that logs once and returns 0.
# Also writes src/OBSE/CommandTable_Decls.h and syncs the OBSE file list in src/Oblivion.vcproj.
import argparse, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OBSE = os.path.join(ROOT, 'src', 'OBSE')
STUBS = os.path.join(OBSE, 'stubs')

# parse routines the port implements; anything else falls back to the default parser
KNOWN_PARSE = {'Cmd_Default_Parse', 'Cmd_Expression_Parse', 'Cmd_Let_Parse', 'Cmd_BeginLoop_Parse',
               'Cmd_Function_Parse', 'Cmd_Call_Parse', 'Cmd_Plugin_Default_Parse', 'Cmd_EventHandler_Parse'}


def strip_comments(s):
    out, i, n = [], 0, len(s)
    while i < n:
        c = s[i]
        if c in '"\'':
            j = i + 1
            while j < n and s[j] != c:
                j += 2 if s[j] == '\\' else 1
            out.append(s[i:j + 1])
            i = j + 1
        elif s.startswith('//', i):
            while i < n and s[i] != '\n':
                i += 1
        elif s.startswith('/*', i):
            j = s.find('*/', i + 2)
            out.append('\n' * s.count('\n', i, j))
            i = j + 2
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def preprocess(text):
    """Resolve #if blocks for the game build (OBLIVION=1, _DEBUG=0); unknown conditions count as true."""
    def cond(expr):
        e = expr.strip()
        if re.fullmatch(r'(defined\s*\(?\s*OBLIVION\s*\)?|OBLIVION)', e):
            return True
        if re.fullmatch(r'!\s*(defined\s*\(?\s*OBLIVION\s*\)?|OBLIVION)', e):
            return False
        if e in ('0',) or re.fullmatch(r'(defined\s*\(?\s*_DEBUG\s*\)?|_DEBUG)', e):
            return False
        if e == '1':
            return True
        return True
    out, stack = [], []
    for line in text.split('\n'):
        m = re.match(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)', line)
        if m:
            d, rest = m.group(1), m.group(2)
            parent = all(a for a, _ in stack)
            if d == 'if':
                c = cond(rest)
                stack.append((c, c))
            elif d == 'ifdef':
                c = cond(rest)
                stack.append((c, c))
            elif d == 'ifndef':
                c = not cond(rest)
                stack.append((c, c))
            elif d == 'elif':
                _, taken = stack.pop()
                c = (not taken) and cond(rest)
                stack.append((c, taken or c))
            elif d == 'else':
                _, taken = stack.pop()
                stack.append((not taken, True))
            elif d == 'endif':
                stack.pop()
            out.append('')
            continue
        out.append(line if all(a for a, _ in stack) else '')
    return '\n'.join(out)


def split_top(s):
    parts, depth, cur, i = [], 0, [], 0
    while i < len(s):
        c = s[i]
        if c in '"\'':
            j = i + 1
            while j < len(s) and s[j] != c:
                j += 2 if s[j] == '\\' else 1
            cur.append(s[i:j + 1])
            i = j + 1
            continue
        if c in '({[':
            depth += 1
        elif c in ')}]':
            depth -= 1
        if c == ',' and depth == 0:
            parts.append(''.join(cur).strip())
            cur = []
        else:
            cur.append(c)
        i += 1
    if ''.join(cur).strip():
        parts.append(''.join(cur).strip())
    return parts


def match_close(s, i, open_c, close_c):
    depth = 0
    while i < len(s):
        c = s[i]
        if c in '"\'':
            j = i + 1
            while j < len(s) and s[j] != c:
                j += 2 if s[j] == '\\' else 1
            i = j + 1
            continue
        if c == open_c:
            depth += 1
        elif c == close_c:
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def cstr(x):
    return '"' + x.replace('\\', '\\\\').replace('"', '\\"') + '"'


def parse_defs(path):
    """kCommandInfo name -> dict(name, alt, help, ref, nparams, params, parse, flags) for one xOBSE source file."""
    text = preprocess(strip_comments(open(path, encoding='latin-1').read()))
    defs = {}
    for m in re.finditer(r'(?:static\s+)?CommandInfo\s+\(?(\w+)\)?\s*=\s*\{', text):
        end = match_close(text, m.end() - 1, '{', '}')
        f = split_top(text[m.end():end])
        if len(f) < 10:
            continue
        defs[m.group(1)] = dict(name=f[0], alt=f[1], help=f[3], ref=f[4], nparams=f[5], params=f[6],
                                parse=f[8], flags=f[10] if len(f) > 10 else '0')
    for m in re.finditer(r'\b(DEFINE_COMMAND|DEFINE_COMMAND_DEPRECATED|DEFINE_COMMAND_PLUGIN|DEFINE_COMMAND_CONDITIONAL|'
                         r'DEFINE_COMMAND_CONDITIONAL_ALTNAME|DEFINE_CMD_COND|DEFINE_CMD_ALT)\s*\(', text):
        macro = m.group(1)
        end = match_close(text, m.end() - 1, '(', ')')
        a = split_top(text[m.end():end])
        alt = '""'
        if macro in ('DEFINE_CMD_ALT', 'DEFINE_COMMAND_CONDITIONAL_ALTNAME'):
            name, alt, a = a[0], cstr(a[1]), [a[0]] + a[2:]
        name = a[0]
        if macro in ('DEFINE_CMD_COND', 'DEFINE_CMD_ALT'):
            desc, ref, params = a[1], a[2], a[3]
            nparams = 'SIZEOF_ARRAY(%s, ParamInfo)' % params if params not in ('NULL', '0') else '0'
        else:
            desc, ref, nparams, params = a[1], a[2], a[3], a[4]
        flags = {'DEFINE_COMMAND_DEPRECATED': 'CommandInfo_Deprecated', 'DEFINE_CMD_COND': '1'}.get(macro, '0')
        parse = 'NULL' if macro == 'DEFINE_COMMAND_PLUGIN' else 'Cmd_Default_Parse'
        defs['kCommandInfo_' + name] = dict(name=cstr(name), alt=alt, help=cstr(' '.join(desc.split())), ref=ref,
                                            nparams=nparams, params=params, parse=parse, flags=flags)
    return text, defs


def param_arrays(text):
    res = {}
    for m in re.finditer(r'(?:static\s+)?(?:const\s+)?ParamInfo\s+(\w+)\s*\[[^\]]*\]\s*=\s*\{', text):
        end = match_close(text, m.end() - 1, '{', '}')
        semi = text.find(';', end)
        res[m.group(1)] = text[m.start():semi + 1]
    return res


def init_refs(xobse):
    """kCommandInfo symbols registered by CommandTable::Init, in order."""
    text = strip_comments(open(os.path.join(xobse, 'obse', 'obse', 'CommandTable.cpp'), encoding='latin-1').read())
    body = text[text.find('void CommandTable::Init'):text.find('void CommandTable::Read')]
    body = preprocess(body)
    refs = []
    for m in re.finditer(r'g_scriptCommands\.Add\(\s*&(\w+)|ADD_CMD(?:_RET)?\s*\(\s*(\w+)', body):
        sym = m.group(1) or 'kCommandInfo_' + m.group(2)
        refs.append(sym)
    return refs


def ported_symbols():
    syms = set()
    for dp, _, fs in os.walk(OBSE):
        if os.path.abspath(dp).startswith(os.path.abspath(STUBS)):
            continue
        for f in fs:
            if f.endswith('.cpp'):
                t = strip_comments(open(os.path.join(dp, f), encoding='latin-1').read())
                syms.update(re.findall(r'CommandInfo\s+\(?(kCommandInfo_\w+|k\w+Command)\)?\s*=', t))
                syms.update('kCommandInfo_' + n for n in re.findall(
                    r'\bDEFINE_(?:COMMAND\w*|CMD_\w+)\s*\(\s*(\w+)', t))
    return syms


def sync_vcproj():
    path = os.path.join(ROOT, 'src', 'Oblivion.vcproj')
    text = open(path, encoding='utf-8').read()
    nl = '\r\n' if '\r\n' in text else '\n'
    files = []
    for dp, _, fs in os.walk(OBSE):
        for f in sorted(fs):
            if f.endswith(('.cpp', '.h', '.inl')):
                files.append(os.path.relpath(os.path.join(dp, f), os.path.join(ROOT, 'src')))
    files.sort(key=str.lower)
    entries = []
    for f in files:
        e = '\t\t\t<File' + nl + '\t\t\t\tRelativePath="%s"' % f + nl + '\t\t\t\t>' + nl
        if f.endswith('.cpp'):
            e += ('\t\t\t\t<FileConfiguration' + nl + '\t\t\t\t\tName="Release GOG|Win32"' + nl + '\t\t\t\t\t>' + nl +
                  '\t\t\t\t\t<Tool' + nl + '\t\t\t\t\t\tName="VCCLCompilerTool"' + nl +
                  '\t\t\t\t\t\tAdditionalOptions="/std:c++20 /permissive"' + nl + '\t\t\t\t\t/>' + nl +
                  '\t\t\t\t</FileConfiguration>' + nl)
        entries.append(e + '\t\t\t</File>' + nl)
    block = ('\t\t<Filter' + nl + '\t\t\tName="OBSE"' + nl + '\t\t\t>' + nl + ''.join(entries) + '\t\t</Filter>' + nl)
    pat = re.compile(r'\t\t<Filter\r?\n\t\t\tName="OBSE"\r?\n.*?\t\t</Filter>\r?\n', re.S)
    if pat.search(text):
        text = pat.sub(lambda _: block, text)
    else:
        i = text.rfind('\t</Files>')
        text = text[:i] + block + text[i:]
    open(path, 'w', encoding='utf-8', newline='').write(text)
    return len(files)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--xobse', required=True)
    a = ap.parse_args()
    src = os.path.join(a.xobse, 'obse', 'obse')
    refs = init_refs(a.xobse)
    ported = ported_symbols()
    owner, files = {}, {}
    for f in sorted(os.listdir(src)):
        if f.endswith(('.cpp', '.h')) and f != 'CommandTable.cpp':
            text, defs = parse_defs(os.path.join(src, f))
            files[f] = (text, defs)
            for k in defs:
                owner.setdefault(k, f)
    os.makedirs(STUBS, exist_ok=True)
    for old in os.listdir(STUBS):
        os.remove(os.path.join(STUBS, old))
    shared = set(param_arrays(open(os.path.join(src, 'ParamInfos.h'), encoding='latin-1').read()))
    byfile, missing = {}, []
    for sym in dict.fromkeys(refs):
        if sym in ported:
            continue
        if sym not in owner:
            missing.append(sym)
            continue
        byfile.setdefault(owner[sym], []).append(sym)
    nstub = 0
    for f, syms in sorted(byfile.items()):
        text, defs = files[f]
        arrays = param_arrays(text)
        hdr = os.path.splitext(f)[0] + '.h'
        if hdr in files:
            arrays.update(param_arrays(files[hdr][0]))
        out = ['// Generated by toolchain/tools/obse_gen.py from xOBSE %s: commands not ported yet.' % f,
               '// They keep their opcode, name and parameters; running one logs once and returns 0.',
               '#include "OBSE/CommandTable.h"', '#include "OBSE/ParamInfos.h"', '#include "OBSE/ScriptUtils.h"', '']
        done = set()
        for sym in syms:
            p = defs[sym]['params']
            if p in arrays and p not in shared and p not in done:
                out.append(arrays[p])
                done.add(p)
        out.append('')
        for sym in syms:
            d = defs[sym]
            parse = d['parse'] if d['parse'] in KNOWN_PARSE else 'Cmd_Default_Parse'
            p = d['params'] if d['params'] not in ('0',) else 'NULL'
            out.append('CommandInfo %s = { %s, %s, 0, %s, %s, %s, %s, Cmd_Unported_Execute, %s, NULL, %s };'
                       % (sym, d['name'], d['alt'], d['help'], d['ref'], d['nparams'], p, parse, d['flags']))
            nstub += 1
        name = 'Unported_' + os.path.splitext(f)[0] + '.cpp'
        open(os.path.join(STUBS, name), 'w', newline='\r\n').write('\n'.join(out) + '\n')
    decl = ['// Generated by toolchain/tools/obse_gen.py: every command CommandTable::Init registers.',
            '#pragma once', '#include "OBSE/CommandTable.h"', '']
    decl += ['extern CommandInfo %s;' % s for s in dict.fromkeys(refs)]
    open(os.path.join(OBSE, 'CommandTable_Decls.h'), 'w', newline='\r\n').write('\n'.join(decl) + '\n')
    n = sync_vcproj()
    print('%d registrations, %d unique, %d ported, %d stubbed in %d files, %d vcproj files'
          % (len(refs), len(set(refs)), len(set(refs) & ported), nstub, len(byfile), n))
    if missing:
        print('no definition found:', ' '.join(missing))


if __name__ == '__main__':
    main()
