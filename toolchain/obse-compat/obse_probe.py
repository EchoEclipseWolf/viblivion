"""Run a legacy OBSE DLL against an offline, 32-bit guest interface."""

import argparse
from contextlib import contextmanager
import hashlib
import json
import struct
import sys
from pathlib import Path

import pefile
from speakeasy import Speakeasy, SpeakeasyError
from speakeasy.report import RunType


class ProbeError(Exception):
    pass


def words(*values):
    return struct.pack(f"<{len(values)}I", *values)


COMMAND = struct.Struct("<4I2H5I")  # Win32 CommandInfo, including two UInt16 fields
BUILTINS = {"GetAVModC": 0x196C, "ModAVModC": 0x196E, "SetAVModC": 0x1970}
AAV_SHA256 = "103ce23e9011a2024aa1d5f8ccbfe64a4f7e34d9bade281a8e0f9d65a43909fe"
MAX_RECORD_BYTES = 1024 * 1024
MAX_RECORDS = 4096


class Probe:
    def __init__(self, se, report, text_ranges, handle):
        self.se = se
        self.report = report
        self.text_ranges = text_ranges
        self.handle = handle
        self.opcode_base = None
        self.command_buffer = None
        self.custom_command_metadata = False
        self.functions = []
        self.commands = {}
        self.mirrors = {}
        self.callbacks = {}
        self.obse_listener = None
        self.opcode = None
        self.begin_save()
        self.begin_read([])
        self.stop_reason = None
        self.stage = "startup"

        # Each byte is an x86 cdecl RET. The hook sets EAX and the guest
        # instruction consumes the return address on the guest stack.
        self.gates = self.blob(b"\xc3" * 128)
        se.add_code_hook(self.dispatch, self.gates, self.gates + 127)

    def blob(self, data):
        address = self.se.mem_alloc(len(data), tag="obse.probe")
        self.se.mem_write(address, data)
        return address

    def string(self, address):
        if not address:
            return ""
        return self.se.read_mem_string(address, max_chars=256)

    def gate(self, name, argc=0, fn=None):
        if len(self.functions) >= 128:
            raise ProbeError("guest callback table is full")
        address = self.gates + len(self.functions)
        self.functions.append((name, argc, fn))
        return address

    def dispatch(self, emu, address, size):
        try:
            name, argc, fn = self.functions[address - self.gates]
            if fn is None:
                raise ProbeError(f"unimplemented OBSE callback {name}")
            args = ()
            if argc:
                stack_args = self.se.mem_read(self.se.get_stack_ptr() + 4, 4 * argc)
                args = struct.unpack(f"<{argc}I", stack_args)
            result = fn(*args)
            self.se.reg_write("eax", int(result or 0))
        except Exception as exc:
            self.stop_reason = str(exc)
            self.se.stop()

    def interface(self, version):
        for name, opcode in BUILTINS.items():
            name_ptr = self.blob(name.encode() + b"\0")
            handler = self.gate(name)
            addr = self.blob(COMMAND.pack(name_ptr, 0, opcode, 0, 1, 0, 0, handler, 0, 0, 0))
            self.mirrors[name] = (addr, handler)

        def set_callback(name):
            def register(handle, callback):
                if handle != self.handle or not any(lo <= callback < hi for lo, hi in self.text_ranges):
                    raise ProbeError(f"unexpected plugin handle {handle}")
                self.callbacks[name] = callback
            return self.gate(name, 2, register)

        serialization = self.blob(words(
            1, set_callback("save"), set_callback("load"), set_callback("new_game"),
            self.gate("WriteRecord", 4, self.write_record),
            self.gate("OpenRecord", 2, self.open_record),
            self.gate("WriteRecordData", 2, self.write_data),
            self.gate("GetNextRecordInfo", 3, self.next_record),
            self.gate("ReadRecordData", 2, self.read_data),
            self.gate("ResolveRefID"), set_callback("preload"), self.gate("PeekNextRecordInfo"),
        ))
        messaging = self.blob(words(1, self.gate("RegisterListener", 3, self.listen), self.gate("Dispatch")))
        table_names = ("Start", "End", "GetByOpcode", "GetByName", "GetReturnType",
                       "GetRequiredOBSEVersion", "GetParentPlugin", "Replace")
        table_slots = [self.gate(n, 1, self.by_name) if n == "GetByName" else self.gate(n) for n in table_names]
        cmd_table = self.blob(words(*table_slots))
        script = self.blob(words(*(self.gate(n) for n in ("CallFunction", "GetFunctionParams",
                                                          "ExtractArgsEx", "ExtractFormatStringArgs", "IsUserFunction"))))
        interfaces = {1: serialization, 4: messaging, 6: cmd_table, 7: script}

        def query_interface(i):
            self.report["interfaces_requested"].append(i)
            return interfaces.get(i, 0)

        return self.blob(words(
            version, 0x010201A0, 0, 0,
            self.gate("RegisterCommand", 1, self.register), self.gate("SetOpcodeBase", 1, self.set_base),
            self.gate("QueryInterface", 1, query_interface), self.gate("GetPluginHandle", 0, lambda: self.handle),
            self.gate("RegisterTypedCommand", 2, self.register), self.gate("GetOblivionDirectory"),
            self.gate("GetPluginLoaded"), self.gate("GetPluginVersion"),
        ))

    def set_base(self, opcode):
        if self.stage != "OBSEPlugin_Load" or not 0x1400 <= opcode <= 0x7FFF:
            raise ProbeError(f"unexpected opcode base {opcode:#x} in {self.stage}")
        self.opcode = opcode
        if self.opcode_base is None:
            self.opcode_base = opcode

    def register(self, ptr, return_type=0):
        if self.stage != "OBSEPlugin_Load" or self.opcode is None or self.opcode > 0x7FFF:
            raise ProbeError("command registration requires an opcode base during Load")
        if len(self.commands) >= 4096:
            raise ProbeError("too many commands")
        if self.opcode in self.commands:
            raise ProbeError(f"duplicate plugin opcode {self.opcode:#x}")
        name, alias, _, _, parent, count, params, execute, parse, evaluate, flags = COMMAND.unpack(self.se.mem_read(ptr, COMMAND.size))
        self.custom_command_metadata |= bool(parse or evaluate or flags)
        if not name:
            raise ProbeError("registered command is missing its long name")
        cmd = {"opcode": self.opcode, "name": self.string(name), "alias": self.string(alias),
               "requires_reference": bool(parent), "parameter_count": count, "return_type": return_type}
        self.report["commands"].append(cmd)
        self.commands[self.opcode] = (cmd, params, execute)
        self.opcode += 1
        return True

    def by_name(self, ptr):
        name = self.string(ptr).casefold()
        return next((addr for key, (addr, _) in self.mirrors.items() if key.casefold() == name), 0)

    def overrides(self):
        return [name for name, (addr, original) in self.mirrors.items()
                if self.se.mem_read(addr + 24, 4) != words(original)]

    def listen(self, handle, sender, callback):
        if handle != self.handle or not any(lo <= callback < hi for lo, hi in self.text_ranges):
            return False
        sender_name = self.string(sender) if sender else None
        if sender_name is not None and sender_name.casefold() != "obse":
            return False
        if sender_name is not None and self.obse_listener is None:
            self.obse_listener = callback
        if sender_name not in self.report["listeners"]:
            self.report["listeners"].append(sender_name)
        return True

    def post_load(self, obse_version):
        if self.obse_listener is None:
            return
        sender = self.blob(b"OBSE\0")
        messages = [(0, "PostLoad")]
        if obse_version >= 20:
            messages.append((9, "PostPostLoad"))
        for message_id, name in messages:
            msg = self.blob(words(sender, message_id, 0, 0))
            self.call(name, self.obse_listener, [msg])
            self.report["messages_delivered"].append(name)

    def begin_read(self, records):
        self.record_iter = iter(records)
        self.remaining = b""

    def next_record(self, kind_ptr, version_ptr, length_ptr):
        record = next(self.record_iter, None)
        if record is None:
            self.remaining = b""
            return False
        kind, version, self.remaining = record
        for address, value in ((kind_ptr, kind), (version_ptr, version), (length_ptr, len(self.remaining))):
            self.se.mem_write(address, words(value))
        return True

    def read_data(self, dest, length):
        data = self.remaining[:length]
        if data:
            self.se.mem_write(dest, bytes(data))
        self.remaining = self.remaining[len(data):]
        return len(data)

    def begin_save(self):
        self.saved_records = []
        self.saved_size = 0

    def open_record(self, kind, version):
        if len(self.saved_records) >= MAX_RECORDS or self.saved_size + 12 > MAX_RECORD_BYTES:
            raise ProbeError("co-save exceeds record count or byte limit")
        self.saved_size += 12
        self.saved_records.append((kind, version, bytearray()))
        return True

    def write_data(self, src, length):
        if not self.saved_records:
            return False
        data = self.saved_records[-1][2]
        if length + self.saved_size > MAX_RECORD_BYTES:
            raise ProbeError("co-save record exceeded probe limit")
        if length:
            data.extend(self.se.mem_read(src, length))
            self.saved_size += length
        return True

    def write_record(self, kind, version, src, length):
        self.open_record(kind, version)
        return self.write_data(src, length)

    def checked_run(self, run):
        if self.stop_reason:
            raise ProbeError(f"{self.stage}: {self.stop_reason}")
        if run.error:
            err = run.error
            detail = [str(getattr(err.type, "value", err.type))]
            if err.address is not None:
                detail.append(f"at {err.address:#010x}")
            if err.pc is not None:
                detail.append(f"(guest PC {err.pc:#010x})")
            if err.message:
                detail.append(str(err.message))
            raise ProbeError(f"{self.stage}: {' '.join(detail)}")
        if run.return_value is None:
            raise ProbeError(f"{self.stage}: guest did not return")
        return run.return_value

    def call(self, label, addr, params):
        self.stage = label
        self.se.call(addr, params)
        # A game can call the same command repeatedly. Read the completed run
        # directly instead of rebuilding the report for the whole session.
        run = self.se.emu.get_current_run()
        if run is None or run.start_addr != addr:
            raise ProbeError(f"{label}: emulator did not run the requested entry point")
        return self.checked_run(run)

    def execute(self, name):
        for cmd, _, _ in self.commands.values():
            if name.casefold() not in (cmd["name"].casefold(), cmd["alias"].casefold()):
                continue
            return self.execute_zero(cmd["opcode"])
        raise ProbeError(f"unknown registered command {name!r}")

    def execute_zero(self, opcode):
        cmd, params, handler = self.commands[opcode]
        if cmd["requires_reference"] or cmd["parameter_count"] or cmd["return_type"]:
            raise ProbeError("expected a zero-argument numeric command")
        if self.command_buffer is None:
            self.command_buffer = self.blob(bytes(16))
        result = self.command_buffer
        self.se.mem_write(result, bytes(16))
        if not self.call(cmd["name"], handler, [params, result + 12, 0, 0, 0, 0, result, result + 8]) & 0xFF:
            raise ProbeError(f"{cmd['name']} returned false")
        return struct.unpack("<d", self.se.mem_read(result, 8))[0]


CONFIG = {
    "runs": {"exports": False, "children": False},
    "limits": {"per_run_time": 15, "api_calls": 5000},
    "memory": {"accesses": False, "strings": False, "final_contents": False, "dynamic_code_contents": {"enabled": False}},
    "code": {"coverage": False}, "exceptions": {"dispatch": False}, "apis": {"stubs": False},
    "modules": {"stubs": False},
}


def new_report():
    return {"status": "blocked", "commands": [], "interfaces_requested": [], "listeners": [], "messages_delivered": []}


def bind_game_thread(se):
    # Speakeasy 2.1 constructs a fresh emulator thread for every call lacking
    # a thread. Reuse the DLL entry thread for main-thread game callbacks so
    # its TLS survives and the process's thread list stays bounded.
    emu = se.emu
    game_thread = emu.get_current_thread()
    enqueue = emu.add_run

    def enqueue_on_game_thread(run):
        if run.type == RunType.CALL and run.thread is None:
            run.thread = game_thread
        return enqueue(run)

    emu.add_run = enqueue_on_game_thread


@contextmanager
def load_guest(dll, obse_version, report, *, handle=1, aav=False, live=False):
    with dll.open("rb") as stream:
        data = stream.read(64 * 1024 * 1024 + 1)
    if len(data) > 64 * 1024 * 1024:
        raise ProbeError("plugin file exceeds 64 MiB")
    report["sha256"] = hashlib.sha256(data).hexdigest()
    with pefile.PE(data=data, fast_load=True) as pe:
        if pe.FILE_HEADER.Machine != 0x14C or pe.OPTIONAL_HEADER.Magic != 0x10B or not pe.is_dll() or pe.is_driver():
            raise ProbeError("expected a 32-bit x86 Windows user-mode DLL")
        text_sections = [(s.VirtualAddress, s.Misc_VirtualSize) for s in pe.sections if s.IMAGE_SCN_MEM_EXECUTE]
    if aav and report["sha256"] != AAV_SHA256:
        raise ProbeError("the AAV smoke fixture requires the original AddActorValues v1.0 game DLL")

    se = Speakeasy(config=CONFIG, auto_mount=False)
    try:
        mod = se.load_module(data=data, filename=dll.name)
        exports = {item.name: item.address for item in mod.get_exports()}
        for name in ("OBSEPlugin_Query", "OBSEPlugin_Load"):
            if name not in exports:
                raise ProbeError(f"missing export {name}")
        se.run_module(mod)
        for run in se.get_report().runs:
            if run.error:
                raise ProbeError(f"DLL initialization failed: {run.error.type} at {run.start_address:#010x}")
            if run.type.value == "dll_entry" and not run.return_value:
                raise ProbeError("DLL initialization failed: entry point returned false")
        text_ranges = [(mod.base + rva, mod.base + rva + length) for rva, length in text_sections]
        probe = Probe(se, report, text_ranges, handle)
        if live:
            bind_game_thread(se)
        if aav or (live and report["sha256"] == AAV_SHA256):
            from aav_fixture import prepare_aav
            prepare_aav(probe)
        api = probe.interface(obse_version)
        info = probe.blob(bytes(12))
        accepted = probe.call("OBSEPlugin_Query", exports["OBSEPlugin_Query"], [api, info]) & 0xFF
        info_version, name, version = struct.unpack("<3I", se.mem_read(info, 12))
        report["plugin"] = {"name": probe.string(name), "version": version, "info_version": info_version}
        if not accepted:
            report["status"] = "query-rejected"
            yield None
            return
        if not name:
            raise ProbeError("Query accepted without returning a plugin name")
        try:
            loaded = probe.call("OBSEPlugin_Load", exports["OBSEPlugin_Load"], [api]) & 0xFF
        finally:
            report["overrides"] = probe.overrides()
            report["serialization_callbacks"] = list(probe.callbacks)
        if not loaded:
            raise ProbeError("OBSEPlugin_Load returned false")
        probe.post_load(obse_version)
        yield probe
    finally:
        se.shutdown()


def inspect_dll(args, report):
    with load_guest(args.dll, args.obse_version, report, aav=args.aav_smoke) as probe:
        if probe is None:
            return
        if args.aav_smoke:
            from aav_fixture import exercise_aav
            report["aav_smoke"] = exercise_aav(probe)
        if args.call_command:
            report["command_result"] = probe.execute(args.call_command)
        report["status"] = "aav-smoke-passed" if args.aav_smoke else "load-returned"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dll", type=Path)
    parser.add_argument("--obse-version", type=int, default=22)
    parser.add_argument("--call-command", metavar="NAME", help="invoke a registered no-argument numeric command")
    parser.add_argument("--aav-smoke", action="store_true", help="exercise AddActorValues v1.0 on synthetic guest pages")
    args = parser.parse_args()
    if not 0 <= args.obse_version <= 0xFFFFFFFF:
        parser.error("OBSE version must be an unsigned 32-bit integer")
    report = new_report()
    try:
        inspect_dll(args, report)
    except (ProbeError, OSError, ValueError, RuntimeError, SpeakeasyError, pefile.PEFormatError, struct.error) as exc:
        report["blocker"] = str(exc)
    print(json.dumps(report, indent=2))
    return 0 if report["status"] in ("load-returned", "aav-smoke-passed") else 1


if __name__ == "__main__":
    sys.exit(main())
