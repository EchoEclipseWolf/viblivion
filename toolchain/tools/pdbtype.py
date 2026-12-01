# Dumps the layout of UDTs from a PDB via dbghelp (offsets, sizes, member types) and flags pointer members.
#   usage: pdbtype.py <exe-or-pdb> TypeName [TypeName ...]       (names may be regexes with --regex)
#          pdbtype.py <exe> --ptrs TypeName ...                    only print whether the type holds pointers
import ctypes, ctypes.wintypes as W, sys, os, re

dbg = ctypes.WinDLL('dbghelp', use_last_error=True)
dbg.SymInitializeW.argtypes = [W.HANDLE, W.LPCWSTR, W.BOOL]
dbg.SymLoadModuleExW.restype = ctypes.c_uint64
dbg.SymLoadModuleExW.argtypes = [W.HANDLE, W.HANDLE, W.LPCWSTR, W.LPCWSTR, ctypes.c_uint64, W.DWORD, ctypes.c_void_p, W.DWORD]
dbg.SymGetTypeInfo.argtypes = [W.HANDLE, ctypes.c_uint64, W.ULONG, ctypes.c_int, ctypes.c_void_p]
dbg.SymGetTypeFromNameW.argtypes = [W.HANDLE, ctypes.c_uint64, W.LPCWSTR, ctypes.c_void_p]
dbg.LocalFree = ctypes.windll.kernel32.LocalFree

H = W.HANDLE(0x1234)
TI_GET_SYMTAG, TI_GET_SYMNAME, TI_GET_LENGTH, TI_GET_TYPE, TI_GET_TYPEID, TI_GET_BASETYPE, TI_GET_ARRAYINDEXTYPEID, \
    TI_FINDCHILDREN, TI_GET_DATAKIND, TI_GET_ADDRESSOFFSET, TI_GET_OFFSET, TI_GET_VALUE, TI_GET_COUNT, TI_GET_CHILDRENCOUNT, \
    TI_GET_BITPOSITION = range(15)
TAG = {7: 'Data', 8: 'Function', 11: 'UDT', 12: 'Enum', 13: 'FunctionType', 14: 'PointerType', 15: 'ArrayType', 16: 'BaseType',
       17: 'Typedef', 18: 'BaseClass', 25: 'VTableShape', 26: 'VTable'}


def info(base, tid, what, ctype=W.DWORD):
    v = ctype()
    ok = dbg.SymGetTypeInfo(H, base, tid, what, ctypes.byref(v))
    return v.value if ok else None


def name(base, tid):
    p = ctypes.c_void_p()
    if dbg.SymGetTypeInfo(H, base, tid, TI_GET_SYMNAME, ctypes.byref(p)) and p.value:
        s = ctypes.wstring_at(p.value)
        dbg.LocalFree(p)
        return s
    return None


def children(base, tid):
    n = info(base, tid, TI_GET_CHILDRENCOUNT) or 0
    if not n:
        return []
    buf = (W.DWORD * (n + 2))()
    buf[0] = n; buf[1] = 0
    if not dbg.SymGetTypeInfo(H, base, tid, TI_FINDCHILDREN, buf):
        return []
    return list(buf[2:2 + n])


def typestr(base, tid, depth=0):
    tag = info(base, tid, TI_GET_SYMTAG)
    if tag == 14:
        return typestr(base, info(base, tid, TI_GET_TYPEID), depth + 1) + '*'
    if tag == 15:
        return typestr(base, info(base, tid, TI_GET_TYPEID), depth + 1) + '[%d]' % (info(base, tid, TI_GET_COUNT) or 0)
    if tag == 16:
        return 'base%d(%d)' % (info(base, tid, TI_GET_BASETYPE) or 0, info(base, tid, TI_GET_LENGTH, ctypes.c_uint64) or 0)
    return name(base, tid) or TAG.get(tag, str(tag))


def has_ptr(base, tid, seen=None):
    seen = seen if seen is not None else set()
    if tid in seen:
        return False
    seen.add(tid)
    tag = info(base, tid, TI_GET_SYMTAG)
    if tag == 14:
        return True
    if tag in (15, 17, 7, 18):
        return has_ptr(base, info(base, tid, TI_GET_TYPEID), seen)
    if tag == 11:
        for c in children(base, tid):
            ct = info(base, c, TI_GET_SYMTAG)
            if ct == 25:
                return True  # vtable pointer
            if ct in (7, 18) and info(base, c, TI_GET_DATAKIND) not in (8,):  # data or base class; 8 = static member
                if info(base, c, TI_GET_DATAKIND) == 6:  # static member
                    continue
                if has_ptr(base, info(base, c, TI_GET_TYPEID), seen):
                    return True
    return False


def dump(base, tid, indent='  ', off0=0, depth=0):
    for c in children(base, tid):
        ct = info(base, c, TI_GET_SYMTAG)
        if ct == 25:
            print('%s%04X vtable*' % (indent, off0)); continue
        if ct not in (7, 18) or info(base, c, TI_GET_DATAKIND) == 6:
            continue
        t = info(base, c, TI_GET_TYPEID)
        off = info(base, c, TI_GET_OFFSET) or 0
        size = info(base, t, TI_GET_LENGTH, ctypes.c_uint64) or 0
        flag = ' <PTR>' if has_ptr(base, t) else ''
        print('%s%04X %-40s %-30s size %X%s' % (indent, off0 + off, typestr(base, t), name(base, c) or '(base)', size, flag))


def main():
    path = sys.argv[1]
    args = sys.argv[2:]
    only_ptrs = '--ptrs' in args
    args = [a for a in args if a != '--ptrs']
    dbg.SymSetOptions(0x2)
    dbg.SymInitializeW(H, os.path.dirname(os.path.abspath(path)), False)
    base = dbg.SymLoadModuleExW(H, None, path, None, 0x10000000, 0x10000000, None, 0)
    if not base:
        sys.exit('load failed %d' % ctypes.get_last_error())
    for tname in args:
        buf = ctypes.create_string_buffer(88 + 2048)
        ctypes.c_uint32.from_buffer(buf, 0).value = 88
        ctypes.c_uint32.from_buffer(buf, 80).value = 1000
        if not dbg.SymGetTypeFromNameW(H, base, tname, buf):
            print('%s: not found' % tname); continue
        tid = ctypes.c_uint32.from_buffer(buf, 4).value
        size = info(base, tid, TI_GET_LENGTH, ctypes.c_uint64)
        p = has_ptr(base, tid)
        print('%s: size %X%s' % (tname, size or 0, '  HAS POINTERS' if p else ''))
        if not only_ptrs:
            dump(base, tid)


if __name__ == '__main__':
    main()
