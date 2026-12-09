"""Run a legacy OBSE DLL against an offline, 32-bit guest interface."""

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

import pefile
from speakeasy import Speakeasy, SpeakeasyError


class ProbeError(Exception):
    pass


def words(*values):
    return struct.pack(f"<{len(values)}I", *values)


COMMAND = struct.Struct("<4I2H5I")  # Win32 CommandInfo, including two UInt16 fields
BUILTINS = {"GetAVModC": 0x196C, "ModAVModC": 0x196E, "SetAVModC": 0x1970}
AAV_SHA256 = "103ce23e9011a2024aa1d5f8ccbfe64a4f7e34d9bade281a8e0f9d65a43909fe"
MAX_RECORD_BYTES = 1024 * 1024


class Probe:
    def __init__(self, se, report, text_ranges):
        self.se = se
        self.report = report
        self.text_ranges = text_ranges
        self.functions = []
        self.commands = {}
        self.mirrors = {}
        self.callbacks = {}
        self.obse_listener = None
        self.opcode = None
        self.saved_records = []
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
                if handle != 1:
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
            self.gate("QueryInterface", 1, query_interface), self.gate("GetPluginHandle", 0, lambda: 1),
            self.gate("RegisterTypedCommand", 2, self.register), self.gate("GetOblivionDirectory"),
            self.gate("GetPluginLoaded"), self.gate("GetPluginVersion"),
        ))

    def set_base(self, opcode):
        if self.stage != "OBSEPlugin_Load" or not 0x1400 <= opcode <= 0x7FFF:
            raise ProbeError(f"unexpected opcode base {opcode:#x} in {self.stage}")
        self.opcode = opcode

    def register(self, ptr, return_type=0):
        if self.stage != "OBSEPlugin_Load" or self.opcode is None or self.opcode > 0x7FFF:
            raise ProbeError("command registration requires an opcode base during Load")
        if self.opcode in self.commands:
            raise ProbeError(f"duplicate plugin opcode {self.opcode:#x}")
        name, alias, _, _, parent, count, params, execute, _, _, _ = COMMAND.unpack(self.se.mem_read(ptr, COMMAND.size))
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
        if handle != 1 or not callback:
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

    def open_record(self, kind, version):
        self.saved_records.append((kind, version, bytearray()))
        return True

    def write_data(self, src, length):
        if not self.saved_records:
            return False
        data = self.saved_records[-1][2]
        if len(data) + length > MAX_RECORD_BYTES:
            raise ProbeError("co-save record exceeded probe limit")
        if length:
            data.extend(self.se.mem_read(src, length))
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
        run = self.se.get_report().runs[-1]
        if run.start_address != addr:
            raise ProbeError(f"{label}: emulator did not run the requested entry point")
        return self.checked_run(run)

    def execute(self, name):
        for cmd, params, handler in self.commands.values():
            if name.casefold() not in (cmd["name"].casefold(), cmd["alias"].casefold()):
                continue
            if cmd["requires_reference"] or cmd["parameter_count"] or cmd["return_type"]:
                raise ProbeError("command probe supports only zero-argument, reference-free numeric commands")
            result = self.blob(bytes(8))
            offset = self.blob(words(0))
            script_data = self.blob(bytes(4))
            if not self.call(name, handler, [params, script_data, 0, 0, 0, 0, result, offset]) & 0xFF:
                raise ProbeError(f"{name} returned false")
            return struct.unpack("<d", self.se.mem_read(result, 8))[0]
        raise ProbeError(f"unknown registered command {name!r}")


CONFIG = {
    "runs": {"exports": False, "children": False},
    "limits": {"per_run_time": 15, "api_calls": 5000},
    "memory": {"accesses": False, "strings": False, "final_contents": False, "dynamic_code_contents": {"enabled": False}},
    "code": {"coverage": False}, "exceptions": {"dispatch": False}, "apis": {"stubs": False},
    "modules": {"stubs": False},
}


def inspect_dll(args, report):
    data = args.dll.read_bytes()
    report["sha256"] = hashlib.sha256(data).hexdigest()
    with pefile.PE(data=data, fast_load=True) as pe:
        if pe.FILE_HEADER.Machine != 0x14C or pe.OPTIONAL_HEADER.Magic != 0x10B or not pe.is_dll() or pe.is_driver():
            raise ProbeError("expected a 32-bit x86 Windows user-mode DLL")
        text_sections = [(s.VirtualAddress, s.Misc_VirtualSize) for s in pe.sections if s.IMAGE_SCN_MEM_EXECUTE]
    if args.aav_smoke and report["sha256"] != AAV_SHA256:
        raise ProbeError("the AAV smoke fixture requires the original AddActorValues v1.0 game DLL")

    se = Speakeasy(config=CONFIG, auto_mount=False)
    try:
        mod = se.load_module(data=data, filename=args.dll.name)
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
        probe = Probe(se, report, text_ranges)
        if args.aav_smoke:
            from aav_fixture import prepare_aav, exercise_aav
            prepare_aav(probe)
        api = probe.interface(args.obse_version)
        info = probe.blob(bytes(12))
        accepted = probe.call("OBSEPlugin_Query", exports["OBSEPlugin_Query"], [api, info]) & 0xFF
        info_version, name, version = struct.unpack("<3I", se.mem_read(info, 12))
        report["plugin"] = {"name": probe.string(name), "version": version, "info_version": info_version}
        if not accepted:
            report["status"] = "query-rejected"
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
        probe.post_load(args.obse_version)
        if args.aav_smoke:
            report["aav_smoke"] = exercise_aav(probe)
        if args.call_command:
            report["command_result"] = probe.execute(args.call_command)
        report["status"] = "aav-smoke-passed" if args.aav_smoke else "load-returned"
    finally:
        se.shutdown()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dll", type=Path)
    parser.add_argument("--obse-version", type=int, default=22)
    parser.add_argument("--call-command", metavar="NAME", help="invoke a registered no-argument numeric command")
    parser.add_argument("--aav-smoke", action="store_true", help="exercise AddActorValues v1.0 on synthetic guest pages")
    args = parser.parse_args()
    if not 0 <= args.obse_version <= 0xFFFFFFFF:
        parser.error("OBSE version must be an unsigned 32-bit integer")
    report = {"status": "blocked", "commands": [], "interfaces_requested": [], "listeners": [], "messages_delivered": []}
    try:
        inspect_dll(args, report)
    except (ProbeError, OSError, ValueError, RuntimeError, SpeakeasyError, pefile.PEFormatError, struct.error) as exc:
        report["blocker"] = str(exc)
    print(json.dumps(report, indent=2))
    return 0 if report["status"] in ("load-returned", "aav-smoke-passed") else 1


if __name__ == "__main__":
    sys.exit(main())
