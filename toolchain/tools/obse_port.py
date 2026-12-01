# Copies xOBSE source files into src/OBSE and applies the mechanical renames of the port (game types and fields
# of the decomp instead of OBSE's retail layouts). The result still needs a hand pass; compile errors show where.
#   python -I toolchain/tools/obse_port.py --xobse <xOBSE dir> ScriptUtils.cpp ScriptUtils.h ...
import argparse, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PREFIX = '#include "OBSE/obse_prefix.h"\n'

RULES = [
    # includes
    (r'#include\s*"(?:obse/|obse_common/)?(\w+\.(?:h|inl))"', r'#include "OBSE/\1"'),
    (r'#include\s*<(?:obse|obse_common)[/\\](\w+\.(?:h|inl))>', r'#include "OBSE/\1"'),
    (r'#include\s*[<"]common/(\w+\.h)[>"]', r'#include "OBSE/common/\1"'),
    # command handler args: result and the data offset are references
    (r'(?<![\w>.])opcodeOffsetPtr\b', '&opcodeOffset'),
    # parse routines
    (r'UInt32\s+numParams\s*,\s*ParamInfo\s*\*\s*paramInfo', 'UInt16 numParams, const ParamInfo* paramInfo'),
    # forms
    (r'(->|\.)refID\b', r'\1GetFormID()'),
    (r'(->|\.)typeID\b', r'\1GetFormType()'),
    (r'(->|\.)GetEditorID2?\(\)', r'\1GetFormEditorID()'),
    # command table entries
    (r'\bCommandInfo\s*\*', 'SCRIPT_FUNCTION* '),
    (r'->longName\b', '->pFunctionName'), (r'->shortName\b', '->pShortName'), (r'->opcode\b', '->eOutput'),
    (r'->helpText\b', '->pHelpString'), (r'->needsParent\b', '->bReferenceFunction'),
    (r'->numParams\b', '->sParamCount'), (r'->execute\b', '->pExecuteFunction'),
    (r'->parse\b', '->pCompileFunction'),
    # params
    (r'(->|\.)typeStr\b', r'\1pParamName'), (r'(->|\.)isOptional\b', r'\1bOptional'),
    # script line buffer
    (r'(lineBuf|m_lineBuf|lineBuffer)->paramTextLen\b', r'\1->uiSize'),
    (r'(lineBuf|m_lineBuf|lineBuffer)->paramText\b', r'\1->pLine'),
    (r'(lineBuf|m_lineBuf|lineBuffer)->lineOffset\b', r'\1->uiOffset'),
    (r'(lineBuf|m_lineBuf|lineBuffer)->dataBuf\b', r'\1->pOutput'),
    (r'(lineBuf|m_lineBuf|lineBuffer)->dataOffset\b', r'\1->uiOutputSize'),
    (r'(lineBuf|m_lineBuf|lineBuffer)->cmdOpcode\b', r'\1->sExpression'),
    (r'(lineBuf|m_lineBuf|lineBuffer)->callingRefIndex\b', r'\1->uiRefObjectIndex'),
    (r'(lineBuf|m_lineBuf|lineBuffer)->lineNumber\b', r'\1->uiLineNumber'),
    # script buffer
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->scriptText\b', r'\1->input'),
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->dataOffset\b', r'\1->uiOutputOffset'),
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->scriptData\b', r'\1->pOutput'),
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->curLineNumber\b', r'\1->uiLastLineNumber'),
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->scriptName\b', r'\1->cScriptName'),
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->scriptFragment\b', r'\1->bIsPartialScript'),
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->numRefs\b', r'\1->header.refObjectCount'),
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->varCount\b', r'\1->header.variableCount'),
    (r'(scriptBuf|m_scriptBuf|scriptBuffer|buf)->scriptType\b', r'\1->header.type'),
    # casts and base forms: the decomp has real RTTI
    (r'(\(\s*\w+\s*\*\s*\)\s*)?Oblivion_DynamicCast\(\s*([^,]+?),\s*0,\s*RTTI_(\w+),\s*RTTI_(\w+),\s*0\s*\)',
     r'dynamic_cast<\4*>((\3*)(\2))'),
    (r'(\w+)->baseForm\b', r'((TESForm*)\1->GetObjectReference())'),
    (r'\(\*g_dataHandler\)->GetNthModName\(', 'GetNthModName('),
    (r'\*g_thePlayer\b', 'pPlayer'),
    # script locals and globals
    (r'\b(var|m_iterVar|m_refVar|rightVar|leftVar|iterVar|refVar)->data\b', r'\1->fValue'),
    (r'GetVar\(\)->data\b', 'GetVar()->fValue'),
    (r'\bglobal->data\b(?!\s*=[^=])', 'global->GetValue()'),
    (r'\b(refVar|var|callingRef|globalRef)->form\b', r'\1->pForm'),
    (r'\b(varInfo)->idx\b', r'\1->data.uiID'),
    (r'\b(varInfo)->name\b', r'\1->cName'),
    (r', &opcodeOffset([,)])', r', opcodeOffset\1'),
    (r'\(UInt32\s*\*\)\s*result\b', '(UInt32*)&result'),
    (r'(\w+)->TryGetREFRParent\(\)', r'TryGetREFRParent(\1)'),
    (r'(\w+)->GetEventList\(\)', r'\1->GetScriptVariables()'),
    (r'(\w+)->scriptEventList\b', r'\1->GetScriptLocals()'),
    (r'\b(scriptable|scriptForm|scriptableForm)->script\b(?!\s*=[^=])', r'\1->GetFormScript()'),
    (r'(\w+)->IsReference\(\)', r'IsReferenceForm(\1)'),
    # event list
    (r'(eventList|m_eventList)->m_script\b', r'\1->m_pMasterScript'),
    (r'\bScriptEventList::Var\b', 'SCRIPT_LOCAL'),
]


def deref(name, rep):
    """'*name' -> rep where it is a dereference, not a pointer declaration ('double * name')."""
    def sub(m):
        before = m.string[:m.start()].rstrip(' \t')
        after = m.string[m.end():m.end() + 4].lstrip(' \t')
        assign = after[:1] in '=+-*/' and after[:2] != '==' and not after.startswith('->')
        if before and (before[-1].isalnum() or before[-1] in '_]' or (before[-1] == ')' and not assign)):
            return m.group(0)
        return rep
    return re.compile(r'\*\s*%s\b' % name), sub


def port(text):
    for name, rep in (('result', 'result'), ('opcodeOffsetPtr', 'opcodeOffset')):
        pat, fn = deref(name, rep)
        text = pat.sub(fn, text)
    for pat, rep in RULES:
        text = re.sub(pat, rep, text)
    return PREFIX + text


def block_end(text, i, open_c='{', close_c='}'):
    depth = 0
    while i < len(text):
        if text[i] == open_c:
            depth += 1
        elif text[i] == close_c:
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return -1


def drop(path, names):
    """Removes commands from a ported file (handler and definition); obse_gen.py then stubs them again."""
    raw = open(path, 'rb').read().decode('latin-1')
    for name in names:
        m = re.search(r'(?m)^(static )?bool Cmd_%s_(Execute|Eval)\(' % name, raw)
        while m:
            start = m.start()
            end = block_end(raw, raw.index('{', m.end()))
            raw = raw[:start] + raw[end:].lstrip('\r\n')
            m = re.search(r'(?m)^(static )?bool Cmd_%s_(Execute|Eval)\(' % name, raw)
        m = re.search(r'(?m)^(static )?CommandInfo\s+kCommandInfo_%s\s*=\s*\{' % name, raw)
        if m:
            end = raw.index(';', block_end(raw, m.end() - 1)) + 1
            raw = raw[:m.start()] + raw[end:].lstrip('\r\n')
        m = re.search(r'(?m)^\s*DEFINE_\w+\s*\(\s*%s\s*,' % name, raw)
        if m:
            end = raw.index(';', block_end(raw, raw.index('(', m.start()), '(', ')')) + 1
            raw = raw[:m.start()] + raw[end:]
    open(path, 'wb').write(raw.encode('latin-1'))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--xobse')
    ap.add_argument('--force', action='store_true')
    ap.add_argument('--drop', help='comma-separated commands to remove from the one file given')
    ap.add_argument('files', nargs='+')
    a = ap.parse_args()
    if a.drop:
        drop(os.path.join(ROOT, 'src', 'OBSE', a.files[0]), a.drop.split(','))
        return
    for f in a.files:
        src = os.path.join(a.xobse, 'obse', 'obse', f)
        dst = os.path.join(ROOT, 'src', 'OBSE', f)
        if os.path.exists(dst) and not a.force:
            print('exists, skipped:', f)
            continue
        raw = open(src, 'rb').read().decode('latin-1')
        crlf = '\r\n' in raw
        text = port(raw.replace('\r\n', '\n'))
        if crlf:
            text = text.replace('\n', '\r\n')
        open(dst, 'wb').write(text.encode('latin-1'))
        print('ported', f)


if __name__ == '__main__':
    main()
