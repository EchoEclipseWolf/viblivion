# Minimal x64 debugger: reports access violations and fatal exceptions (registers, dbghelp stack walk, raw stack
# scan); on timeout dumps the main thread's stack and kills the exe. OutputDebugString lines print as "ODS:".
#   usage: crashcatch64.py <exe> <cwd> [timeout_seconds=90] [max_first_chance_reports=3]
import ctypes, ctypes.wintypes as W, sys, os, time

exe, cwd = sys.argv[1:3]
trigger = samples_path = None
if len(sys.argv) > 3 and sys.argv[3].lower().endswith('.map'):
    # harness convention: <exe> <cwd> <mapfile> [trigger_file] [samples_file]; the harness owns the timeout
    timeout, max_fc = 1e9, 3
    trigger = sys.argv[4] if len(sys.argv) > 4 and sys.argv[4] else None
    samples_path = sys.argv[5] if len(sys.argv) > 5 and sys.argv[5] else None
else:
    timeout = float(sys.argv[3]) if len(sys.argv) > 3 else 90
    max_fc = int(sys.argv[4]) if len(sys.argv) > 4 else 3
PREFERRED_BASE = 0x140000000   # map file base; ASLR samples are rebased to it
IMAGE_SPAN = 0x4000000
k32 = ctypes.WinDLL('kernel32', use_last_error=True)
dbghelp = ctypes.WinDLL('dbghelp', use_last_error=True)
psapi = ctypes.WinDLL('psapi', use_last_error=True)
k32.ReadProcessMemory.argtypes = [W.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
k32.GetThreadContext.argtypes = [W.HANDLE, ctypes.c_void_p]
k32.ContinueDebugEvent.argtypes = [W.DWORD, W.DWORD, W.DWORD]
k32.TerminateProcess.argtypes = [W.HANDLE, W.UINT]
k32.SuspendThread.argtypes = [W.HANDLE]
psapi.GetMappedFileNameW.argtypes = [W.HANDLE, ctypes.c_void_p, W.LPWSTR, W.DWORD]


class STARTUPINFO(ctypes.Structure):
    _fields_ = [('cb', W.DWORD), ('r', W.LPWSTR), ('d', W.LPWSTR), ('t', W.LPWSTR)] + \
               [(n, W.DWORD) for n in ('x', 'y', 'xs', 'ys', 'xc', 'yc', 'fa', 'fl')] + \
               [('sw', W.WORD), ('cb2', W.WORD), ('r2', ctypes.c_void_p), ('i', W.HANDLE), ('o', W.HANDLE), ('e', W.HANDLE)]
class PI(ctypes.Structure):
    _fields_ = [('hp', W.HANDLE), ('ht', W.HANDLE), ('pid', W.DWORD), ('tid', W.DWORD)]
class EXREC(ctypes.Structure):
    _fields_ = [('code', W.DWORD), ('flags', W.DWORD), ('rec', ctypes.c_void_p), ('addr', ctypes.c_void_p),
                ('n', W.DWORD), ('info', ctypes.c_size_t * 15)]
class EXDBG(ctypes.Structure):
    _fields_ = [('rec', EXREC), ('first', W.DWORD)]
class DEBUG_EVENT(ctypes.Structure):
    _fields_ = [('code', W.DWORD), ('pid', W.DWORD), ('tid', W.DWORD), ('pad', W.DWORD), ('u', ctypes.c_byte * 160)]
class CPDI(ctypes.Structure):
    _fields_ = [('hFile', W.HANDLE), ('hProcess', W.HANDLE), ('hThread', W.HANDLE), ('base', ctypes.c_void_p)]
class ODSI(ctypes.Structure):
    _fields_ = [('ptr', ctypes.c_void_p), ('unicode', W.WORD), ('len', W.WORD)]

REGS = ['rax', 'rcx', 'rdx', 'rbx', 'rsp', 'rbp', 'rsi', 'rdi', 'r8', 'r9', 'r10', 'r11', 'r12', 'r13', 'r14', 'r15', 'rip']


class Ctx:
    """x64 CONTEXT in a 16-byte aligned raw buffer."""
    def __init__(self, hthread):
        self.raw = ctypes.create_string_buffer(1232 + 16)
        self.addr = (ctypes.addressof(self.raw) + 15) & ~15
        ctypes.c_uint32.from_address(self.addr + 0x30).value = 0x10000B  # CONTEXT_FULL (AMD64)
        self.ok = k32.GetThreadContext(hthread, self.addr)

    def __getitem__(self, r):
        return ctypes.c_uint64.from_address(self.addr + 0x78 + 8 * REGS.index(r)).value


si = STARTUPINFO(); si.cb = ctypes.sizeof(si); pi = PI()
if not k32.CreateProcessW(exe, None, None, None, False, 0x2, None, cwd, ctypes.byref(si), ctypes.byref(pi)):
    sys.exit('CreateProcess failed %d' % ctypes.get_last_error())
print('pid', pi.pid, flush=True)

threads = {pi.tid: pi.ht}
image_base = [0]
sym_ready = [False]


def readmem(addr, n):
    buf = ctypes.create_string_buffer(n); got = ctypes.c_size_t()
    k32.ReadProcessMemory(pi.hp, ctypes.c_void_p(addr), buf, n, ctypes.byref(got))
    return buf.raw[:got.value]


def init_syms():
    if sym_ready[0]:
        return
    dbghelp.SymSetOptions(0x2 | 0x10 | 0x4)  # UNDNAME | LOAD_LINES | DEFERRED_LOADS
    dbghelp.SymInitializeW.argtypes = [W.HANDLE, W.LPCWSTR, W.BOOL]
    dbghelp.SymInitializeW(pi.hp, os.path.dirname(os.path.abspath(exe)), True)
    sym_ready[0] = True


def sym(a):
    init_syms()
    buf = ctypes.create_string_buffer(88 + 512)
    ctypes.c_uint32.from_buffer(buf, 0).value = 88
    ctypes.c_uint32.from_buffer(buf, 80).value = 500
    disp = ctypes.c_uint64()
    dbghelp.SymFromAddr.argtypes = [W.HANDLE, ctypes.c_uint64, ctypes.POINTER(ctypes.c_uint64), ctypes.c_void_p]
    s = '%016X' % a
    if dbghelp.SymFromAddr(pi.hp, a, ctypes.byref(disp), buf):
        n = ctypes.c_uint32.from_buffer(buf, 76).value
        s += ' %s+0x%X' % (buf.raw[84:84 + n].decode(errors='replace'), disp.value)
        line = ctypes.create_string_buffer(40)
        ctypes.c_uint32.from_buffer(line, 0).value = 40
        d32 = W.DWORD()
        dbghelp.SymGetLineFromAddr64.argtypes = [W.HANDLE, ctypes.c_uint64, ctypes.POINTER(W.DWORD), ctypes.c_void_p]
        if dbghelp.SymGetLineFromAddr64(pi.hp, a, ctypes.byref(d32), line):
            fn = ctypes.c_char_p(ctypes.c_uint64.from_buffer(line, 24).value).value.decode(errors='replace')
            s += '  [%s:%d]' % (os.path.basename(fn), ctypes.c_uint32.from_buffer(line, 16).value)
    else:
        name = ctypes.create_unicode_buffer(300)
        if psapi.GetMappedFileNameW(pi.hp, ctypes.c_void_p(a), name, 300):
            s += ' (%s)' % os.path.basename(name.value)
    return s


def is_code(v):
    name = ctypes.create_unicode_buffer(300)
    return v > 0x10000 and psapi.GetMappedFileNameW(pi.hp, ctypes.c_void_p(v), name, 300) and \
        name.value.lower().endswith(('.exe', '.dll'))


def stackwalk(hthread, ctx, maxframes=40):
    init_syms()
    frame = ctypes.create_string_buffer(1024)
    def setaddr(off, v):
        ctypes.c_uint64.from_buffer(frame, off).value = v
        ctypes.c_uint32.from_buffer(frame, off + 12).value = 3  # AddrModeFlat
    setaddr(0, ctx['rip']); setaddr(32, ctx['rbp']); setaddr(48, ctx['rsp'])
    cbuf = ctypes.create_string_buffer(1232 + 16)
    caddr = (ctypes.addressof(cbuf) + 15) & ~15
    ctypes.memmove(caddr, ctx.addr, 1232)
    dbghelp.StackWalk64.argtypes = [W.DWORD, W.HANDLE, W.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p,
                                    ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p]
    fta = ctypes.cast(dbghelp.SymFunctionTableAccess64, ctypes.c_void_p).value
    gmb = ctypes.cast(dbghelp.SymGetModuleBase64, ctypes.c_void_p).value
    out = []
    for _ in range(maxframes):
        if not dbghelp.StackWalk64(0x8664, pi.hp, hthread, frame, caddr, None, fta, gmb, None):
            break
        pc = ctypes.c_uint64.from_buffer(frame, 0).value
        if not pc:
            break
        out.append(pc)
    return out


def report(title, tid, full=True):
    h = threads.get(tid)
    ctx = Ctx(h)
    print(title, 'tid', tid, 'at', sym(ctx['rip']), flush=True)
    if not full:
        return
    for r in REGS[:-1]:
        v = ctx[r]
        print('  %-3s = %s' % (r, sym(v) if is_code(v) else '%016X' % v))
    print('  call stack:')
    for pc in stackwalk(h, ctx):
        print('    ' + sym(pc))
    stack = readmem(ctx['rsp'], 8 * 128)
    print('  stack scan (code addresses):')
    n = 0
    for i in range(0, len(stack), 8):
        v = int.from_bytes(stack[i:i + 8], 'little')
        if is_code(v):
            print('   [rsp+%03X] %s' % (i, sym(v))); n += 1
            if n >= 25:
                break
    sys.stdout.flush()


import threading, json
samples = []
sampling = threading.Event()


def sampler():
    ctypes.WinDLL('winmm').timeBeginPeriod(1)
    while not image_base[0] and not sampling.is_set():
        time.sleep(0.01)
    lo = image_base[0]
    hi = lo + IMAGE_SPAN

    def take(tid, ht):
        if k32.SuspendThread(ht) == 0xFFFFFFFF:
            return
        t = time.perf_counter() * 1000.0
        ctx = Ctx(ht)
        stack = readmem(ctx['rsp'], 0x4000) if ctx.ok else b''
        k32.ResumeThread(ht)
        if ctx.ok:
            frames = []
            for i in range(0, len(stack) - 7, 8):
                v = int.from_bytes(stack[i:i + 8], 'little')
                if lo <= v < hi:
                    frames.append(v - lo + PREFERRED_BASE)
                    if len(frames) >= 32:
                        break
            rip = ctx['rip']
            rip = rip - lo + PREFERRED_BASE if lo <= rip < hi else 0
            samples.append((round(t, 3), rip, frames, tid))

    n = 0
    while not sampling.is_set():
        take(pi.tid, pi.ht)
        n += 1
        if n % 4 == 0:   # other threads every ~8 ms
            for tid, ht in list(threads.items()):
                if tid != pi.tid:
                    take(tid, ht)
        time.sleep(0.002)


def write_samples():
    sampling.set()
    if samples_path:
        with open(samples_path, 'w') as f:
            for t, rip, frames, tid in samples:
                f.write(json.dumps({'t': t, 'eip': rip, 's': frames, 'tid': tid, 'main': tid == pi.tid}) + chr(10))


if samples_path:
    k32.ResumeThread.argtypes = [W.HANDLE]
    threading.Thread(target=sampler, daemon=True).start()

ev = DEBUG_EVENT()
fc = [0]
t0 = time.time()
ods = 0
while True:
    got = k32.WaitForDebugEvent(ctypes.byref(ev), 500)
    if time.time() - t0 > timeout:  # checked every iteration: a chatty process never lets the wait time out
        print('TIMEOUT after %.0fs; main thread:' % timeout, flush=True)
        k32.SuspendThread(pi.ht)
        report('main thread', pi.tid)
        k32.TerminateProcess(pi.hp, 1)
        t0 = float('inf')
    if trigger and os.path.exists(trigger):
        print('=== stack dump on request ===', flush=True)
        for tid, ht in list(threads.items()):
            k32.SuspendThread(ht)
            report('thread %d' % tid, tid, True)
            k32.ResumeThread(ht)
        try:
            os.remove(trigger)
        except OSError:
            pass
    if not got:
        continue
    status = 0x00010002  # DBG_CONTINUE
    if ev.code == 3:  # CREATE_PROCESS
        cp = ctypes.cast(ctypes.byref(ev.u), ctypes.POINTER(CPDI)).contents
        image_base[0] = cp.base or 0
        if cp.hFile:
            k32.CloseHandle(cp.hFile)
        print('image base %016X' % image_base[0], flush=True)
    elif ev.code == 2:  # CREATE_THREAD
        threads[ev.tid] = ctypes.cast(ctypes.byref(ev.u), ctypes.POINTER(W.HANDLE))[0]
    elif ev.code == 5:  # EXIT_PROCESS
        print('process exited, code %d after %.1fs' % (ctypes.cast(ctypes.byref(ev.u), ctypes.POINTER(W.DWORD))[0],
                                                       time.time() - t0 if t0 != float('inf') else -1), flush=True)
        write_samples()
        break
    elif ev.code == 8:  # OUTPUT_DEBUG_STRING
        o = ctypes.cast(ctypes.byref(ev.u), ctypes.POINTER(ODSI)).contents
        if ods < 300:
            ods += 1
            data = readmem(o.ptr, o.len * (2 if o.unicode else 1))
            txt = data.decode('utf-16-le' if o.unicode else 'latin-1', errors='replace').rstrip('\0\r\n')
            print('ODS:', txt, flush=True)
    elif ev.code == 1:
        ex = ctypes.cast(ctypes.byref(ev.u), ctypes.POINTER(EXDBG)).contents
        code = ex.rec.code
        if code == 0x80000003 and fc[0] == 0 and not getattr(sys, '_bp_seen', False):
            sys._bp_seen = True  # initial loader breakpoint
        elif code in (0xE06D7363, 0x406D1388, 0x40010006, 0x4001000A) and ex.first:
            status = 0x80010001  # C++ exception / thread name / debug print: let the program handle it
        elif ex.first and code == 0xC0000005:
            fc[0] += 1
            info = ex.rec.info
            what = 'AV %s %016X' % ({0: 'read', 1: 'write', 8: 'exec'}.get(info[0], '?'), info[1])
            if fc[0] <= max_fc:
                report('first-chance %s (%.1fs)' % (what, time.time() - t0), ev.tid, True)
            elif fc[0] < 50:
                report('first-chance %s' % what, ev.tid, False)
            status = 0x80010001
        elif not ex.first or code in (0x80000003, 0xC0000409, 0xC0000374, 0xC00000FD):
            report('EXCEPTION %08X first=%d (%.1fs)' % (code, ex.first, time.time() - t0), ev.tid, True)
            write_samples()
            k32.TerminateProcess(pi.hp, 1)
        else:
            print('first-chance exception %08X at %s' % (code, sym(ex.rec.addr or 0)), flush=True)
            status = 0x80010001
    elif ev.code == 6:  # LOAD_DLL: close the file handle
        k32.CloseHandle(ctypes.cast(ctypes.byref(ev.u), ctypes.POINTER(W.HANDLE))[0])
    k32.ContinueDebugEvent(ev.pid, ev.tid, status)
