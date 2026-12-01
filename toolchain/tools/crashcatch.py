# Minimal x86 debugger: reports the first access violation with registers and stack, resolved via the .map file.
#   usage: crashcatch.py <exe> <cwd> <mapfile> [trigger_file] [samples_file]
import os, ctypes, ctypes.wintypes as W, sys, re, bisect

exe, cwd, mapfile = sys.argv[1:4]
# While trigger_file exists, dump every thread's stack (hangs).
trigger = sys.argv[4] if len(sys.argv) > 4 else None
# samples_file: main-thread stack samples every ~2 ms (QPC ms), JSON lines.
samples_path = sys.argv[5] if len(sys.argv) > 5 and sys.argv[5] else None
k32 = ctypes.WinDLL('kernel32', use_last_error=True)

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
class FSA(ctypes.Structure):
    _fields_ = [('a', W.DWORD * 7), ('reg', ctypes.c_byte * 80), ('cr0', W.DWORD)]
class WOW64_CONTEXT(ctypes.Structure):
    _fields_ = [('flags', W.DWORD)] + [(n, W.DWORD) for n in ('dr0', 'dr1', 'dr2', 'dr3', 'dr6', 'dr7')] + \
               [('fsa', FSA)] + [(n, W.DWORD) for n in ('gs', 'fs', 'es', 'ds', 'edi', 'esi', 'ebx', 'edx', 'ecx', 'eax',
                                                         'ebp', 'eip', 'cs', 'eflags', 'esp', 'ss')] + [('ext', ctypes.c_byte * 512)]

si = STARTUPINFO(); si.cb = ctypes.sizeof(si); pi = PI()
if not k32.CreateProcessW(exe, None, None, None, False, 0x2, None, cwd, ctypes.byref(si), ctypes.byref(pi)):
    sys.exit('CreateProcess failed %d' % ctypes.get_last_error())

threads = {pi.tid: pi.ht}

import threading, time, json
samples = []
sampling = threading.Event()


def sampler():
    ctypes.WinDLL('winmm').timeBeginPeriod(1)
    while not sampling.is_set():
        if k32.SuspendThread(pi.ht) != 0xFFFFFFFF:
            t = time.perf_counter() * 1000.0
            ctx = WOW64_CONTEXT(); ctx.flags = 0x10007
            ok = k32.Wow64GetThreadContext(pi.ht, ctypes.byref(ctx))
            stack = readmem(ctx.esp, 0x4000) if ok else b''
            k32.ResumeThread(pi.ht)
            if ok:
                frames = []
                for i in range(0, len(stack) - 3, 4):
                    v = int.from_bytes(stack[i:i + 4], 'little')
                    if 0x401000 <= v < 0xA00000:
                        frames.append(v)
                        if len(frames) >= 32:
                            break
                samples.append((round(t, 3), ctx.eip, frames))
        time.sleep(0.002)


def write_samples():
    sampling.set()
    if samples_path:
        with open(samples_path, 'w') as f:
            for t, eip, frames in samples:
                f.write(json.dumps({'t': t, 'eip': eip, 's': frames}) + chr(10))


def readmem(addr, n):
    buf = ctypes.create_string_buffer(n); got = ctypes.c_size_t()
    k32.ReadProcessMemory(pi.hp, ctypes.c_void_p(addr), buf, n, ctypes.byref(got))
    return buf.raw[:got.value]

syms = []
for line in open(mapfile, errors='replace'):
    m = re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(i\s+)?(\S+)', line)
    if m: syms.append((int(m.group(2), 16), m.group(1), m.group(5)))
syms.sort(); keys = [s[0] for s in syms]
def sym(a):
    i = bisect.bisect_right(keys, a) - 1
    return '%08X %s+0x%X (%s)' % (a, syms[i][1], a - syms[i][0], syms[i][2]) if i >= 0 and 0x400000 <= a < 0x2000000 else '%08X' % a

if samples_path:
    threading.Thread(target=sampler, daemon=True).start()
ev = DEBUG_EVENT()
firstchance = [0]
def dump_threads():
    for tid, h in list(threads.items()):
        if not h:
            continue
        k32.SuspendThread(h)
        ctx = WOW64_CONTEXT(); ctx.flags = 0x10007
        ok = k32.Wow64GetThreadContext(h, ctypes.byref(ctx))
        print('THREAD %d eip %s' % (tid, sym(ctx.eip) if ok else '?'), flush=True)
        if ok:
            stack = readmem(ctx.esp, 0x8000)
            shown = 0
            for i in range(0, len(stack), 4):
                v = int.from_bytes(stack[i:i + 4], 'little')
                if 0x401000 <= v < 0xA00000 and shown < 40:
                    print('   [esp+%03X] %s' % (i, sym(v)), flush=True)
                    shown += 1
        k32.ResumeThread(h)


while True:
    if not k32.WaitForDebugEvent(ctypes.byref(ev), 1000):
        if trigger and os.path.exists(trigger):
            print('=== stack dump on request ===', flush=True)
            dump_threads()
            try:
                os.remove(trigger)
            except OSError:
                pass
        continue
    status = 0x00010002  # DBG_CONTINUE
    if ev.code == 2:  # CREATE_THREAD
        threads[ev.tid] = ctypes.cast(ctypes.byref(ev.u), ctypes.POINTER(W.HANDLE))[0]
    elif ev.code == 5:  # EXIT_PROCESS
        print('process exited'); write_samples(); break
    elif ev.code == 1:
        ex = ctypes.cast(ctypes.byref(ev.u), ctypes.POINTER(EXDBG)).contents
        code = ex.rec.code
        if code in (0x80000003, 0x4000001F):  # (wow64) initial breakpoint
            pass
        elif ex.first and code == 0xC0000005 and firstchance[0] < 20:
            firstchance[0] += 1
            ctx = WOW64_CONTEXT(); ctx.flags = 0x10007
            k32.Wow64GetThreadContext(threads.get(ev.tid), ctypes.byref(ctx))
            print('first-chance AV at %s (continuing)' % sym(ctx.eip), flush=True)
            status = 0x80010001
        elif not ex.first:
            ctx = WOW64_CONTEXT(); ctx.flags = 0x10007
            k32.Wow64GetThreadContext(threads.get(ev.tid), ctypes.byref(ctx))
            print('EXCEPTION %08X first=%d at %s' % (code, ex.first, sym(ctx.eip)))
            for r in ('eax', 'ebx', 'ecx', 'edx', 'esi', 'edi', 'ebp', 'esp'):
                print('  %s = %s' % (r, sym(getattr(ctx, r))))
            stack = readmem(ctx.esp, 4 * 64)
            print('  stack (code addresses only):')
            for i in range(0, len(stack), 4):
                v = int.from_bytes(stack[i:i + 4], 'little')
                if 0x401000 <= v < 0xA00000: print('   [esp+%03X] %s' % (i, sym(v)))
            write_samples(); k32.TerminateProcess(pi.hp, 1); break
        else:
            status = 0x80010001  # DBG_EXCEPTION_NOT_HANDLED
    k32.ContinueDebugEvent(ev.pid, ev.tid, status)
