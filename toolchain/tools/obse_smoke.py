# OBSE command smoke test generator.
#   1. In game (harness console): DumpObseCommands obse\cmds.tsv
#   2. python -I obse_smoke.py --cmds <run>\obse\cmds.tsv --xobse <xOBSE source> --out <run>\obse
#   3. Harness console: RunScriptEach obse\smoke_<Family>.txt (one per family)
# Each command becomes its own script (valid arguments), plus a second one with null refs/forms where it takes any.
# Every script logs "smk <name> <result>" so a crash points at the last command logged.
import argparse, collections, glob, os, re

# sample forms (Oblivion.esm), by vanilla param type (TESScript.h SCRIPT_PARAM_*)
TORCH, SPELL, RACE, WORLD = '0002CF9F', '00014F04', '00000907', '0000003C'
SCRATCH_SPELL = '00097146'   # commands that edit effect lists get this one, so the shared spell keeps its effects
VANILLA = {
    0: '"test"', 1: '0', 2: '1.0', 3: TORCH, 4: 'player', 5: 'Health', 6: 'player', 7: SPELL, 8: 'X',
    9: '00010360', 10: 'Idle', 11: SPELL, 12: '00095246', 13: '000008A0', 14: '00091D1A', 15: RACE,
    16: '0009712F', 17: '00092B1E', 18: 'Male', 19: '0008D9DA', 20: '00081C2C', 21: TORCH, 22: 'n',
    23: '10', 24: '00017537', 25: '00000007', 26: 'player', 27: WORLD, 28: '0', 29: '00097641',
    30: '00097608', 31: '00001872', 32: '0001FD9D', 33: '1', 34: '0008EF42', 35: '00000007', 36: 'player',
    37: '00094CC1',
}
FORMISH = {3, 4, 6, 7, 9, 11, 12, 13, 14, 15, 16, 17, 19, 20, 21, 24, 25, 26, 27, 29, 30, 32, 34, 35, 36, 37}
OBSE = {'N': '0', 'B': '1', 'S': '"test"', 'F': 'player', 'A': 'arr', 'E': 'arr[0]', 'I': '0', 'T': '0',
        'O': '0', 'V': 'sv', 'R': 'arr', 'X': '0'}
# commands that end or derail the run (they get their own tests or need a menu)
SKIP = {'LoadGameEx', 'SetPlayerSkeletonPath', 'DeleteReference', 'TapKey', 'HoldKey', 'ReleaseKey', 'TapControl',
        'HoldControl', 'ReleaseControl', 'MenuTapKey', 'MenuHoldKey', 'MenuReleaseKey', 'MessageBoxEX',
        'OpenTextInput', 'DisableKey', 'DisableControl', 'DisableMouse', 'SetPos_T', 'CopyRace', 'RunBatchScript',
        'testcommand', 'testargcommand', 'SetCameraFOV2', 'ToggleFirstPerson', 'CloseAllMenus', 'ClickMenuButton',
        'Internal_PushExecutionContext', 'Internal_PopExecutionContext'}


def families(xobse):
    fam = {}
    for path in glob.glob(os.path.join(xobse, 'obse', 'obse', 'Commands_*.cpp')):
        name = os.path.basename(path)[len('Commands_'):-4]
        text = open(path, encoding='latin-1').read()
        for m in re.finditer(r'DEFINE_(?:COMMAND|CMD_COND|CMD_ALT|CMD_ALT_COND|CMD_DEPRECATED)\s*\(\s*(\w+)', text):
            fam.setdefault(m.group(1).lower(), name)
        for m in re.finditer(r'CommandInfo\s+kCommandInfo_\w+\s*=\s*\{\s*"([^"]+)"', text):
            fam.setdefault(m.group(1).lower(), name)
    return fam


MUTATORS = ('Set', 'Mod', 'Remove', 'Add', 'Copy', 'Clear')


def script(tag, name, ref, ret, expr, params, null):
    args = []
    mutator = name.startswith(MUTATORS) and ('Effect' in name or 'EI' in name)
    for p in params:
        t, opt = p.split(':')
        if expr:
            a = OBSE.get(t)
            if a is None:
                return None
            if null and t == 'F':
                a = 'nr'
        else:
            t = int(t)
            a = VANILLA.get(t)
            if a is None:
                return None
            if mutator and t in (7, 11):
                a = SCRATCH_SPELL
            if null and t in FORMISH:
                a = 'nr'
        args.append(a)
    call = ('nr.' if null else 'player.') + name if ref == '1' else name
    call = ' '.join([call] + args)
    var, fmt = {'1': ('ref r', 'smk %s %%i'), '2': ('string_var r', 'smk %s %%z'), '3': ('array_var r', None)}.get(
        ret, ('float r', 'smk %s %%g'))
    lines = ['scn %s' % tag, var, 'ref nr', 'array_var arr', 'string_var sv', 'short n', 'begin gamemode',
             'let arr := ar_List 1, 2, 3', 'let sv := "test"', 'PrintToConsole "smk %s begin"' % name]
    if ret in ('4', '5'):
        lines.append(call)
        lines.append('PrintToConsole "smk %s done"' % name)
    elif ret == '3':
        lines += ['let r := %s' % call, 'let n := ar_Size r', 'PrintToConsole "smk %s size %%.0f" n' % name]
    else:
        lines += ['let r := %s' % call, 'PrintToConsole "%s" r' % (fmt % name)]
    lines.append('end')
    return '\n'.join(lines)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--cmds', required=True)
    ap.add_argument('--xobse', required=True)
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    fam = families(a.xobse)
    out = collections.defaultdict(list)
    skipped = []
    for line in open(a.cmds, encoding='latin-1'):
        f = line.rstrip('\n').split('\t')
        if len(f) < 6:
            continue
        op, name, ref, ret, expr, params = f[:6]
        params = [p for p in params.split(',') if p]
        if name in SKIP or name.lower().startswith('con_'):
            skipped.append(name)
            continue
        family = fam.get(name.lower(), 'Other')
        s = script('SmkV%s' % op, name, ref, ret, expr == '1', params, False)
        if s is None:
            skipped.append(name)
            continue
        out[family].append(s)
        if ref == '1' or any(p.split(':')[0] in ('F',) or (p.split(':')[0].isdigit() and int(p.split(':')[0]) in FORMISH)
                             for p in params):
            n = script('SmkN%s' % op, name, ref, ret, expr == '1', params, True)
            if n:
                out[family].append(n)
    for family, scripts in out.items():
        with open(os.path.join(a.out, 'smoke_%s.txt' % family), 'w', newline='\n') as fh:
            fh.write('\n;;\n'.join(scripts) + '\n')
    print('%d families, %d scripts, %d skipped: %s' % (len(out), sum(len(v) for v in out.values()), len(skipped),
                                                        ' '.join(sorted(skipped))[:400]))
    print(' '.join('%s:%d' % (k, len(v)) for k, v in sorted(out.items())))


if __name__ == '__main__':
    main()
