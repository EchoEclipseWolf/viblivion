"""Persistent 32-bit OBSE guest for the game's line-oriented worker pipe."""

import binascii
import math
from pathlib import Path
import re
import struct
import sys

from aav_fixture import HEAD, PCAV, RECORD_VERSION, STATIC_CODES, PlayerCommand, check_patches
from obse_probe import AAV_SHA256, MAX_RECORD_BYTES, MAX_RECORDS, ProbeError, load_guest, new_report


RECORD = struct.Struct("<III")
MAX_LINE = MAX_RECORD_BYTES * 2 + 16
MAX_COMMANDS = 128
AAV_COMMANDS = {0x4003: "AAV_MOD", 0x4006: "AAV_TOKEN_MOD"}
DECIMAL = re.compile(r"[0-9]{1,10}")
FLOAT = re.compile(r"[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?")
IDENTIFIER = re.compile(r"[A-Za-z_][A-Za-z_0-9]{0,126}")


class RequestError(ValueError):
    """A malformed request was rejected before executing any guest code."""


def integer(value):
    if not DECIMAL.fullmatch(value) or int(value) > 0xFFFFFFFF:
        raise RequestError("expected an unsigned decimal integer")
    return int(value)


def unpack_records(payload):
    try:
        data = binascii.unhexlify(payload)
    except (ValueError, binascii.Error) as exc:
        raise RequestError("invalid save hex") from exc
    if len(data) > MAX_RECORD_BYTES:
        raise RequestError("save exceeds worker size limit")
    pos = 0
    records = []
    while pos < len(data):
        if len(records) >= MAX_RECORDS or len(data) - pos < RECORD.size:
            raise RequestError("invalid save record count or header")
        kind, version, length = RECORD.unpack_from(data, pos)
        pos += RECORD.size
        if length > len(data) - pos:
            raise RequestError("truncated save record")
        records.append((kind, version, data[pos:pos + length]))
        pos += length
    return records


def validate_player_records(records):
    if not records:
        raise RequestError("missing AddActorValues header")
    kind, version, header = records[0]
    if ((kind, version) != (HEAD, RECORD_VERSION) or len(header) != 32
            or not header.startswith(b"AddActorValues by JRoush\0")):
        raise RequestError("invalid AddActorValues header")
    seen = set()
    for kind, version, data in records[1:]:
        if (kind, version, len(data)) != (PCAV, RECORD_VERSION, 16):
            raise RequestError("unsupported AddActorValues co-save record")
        code, maximum, offset, damage = struct.unpack("<Ifff", data)
        if code not in STATIC_CODES or code in seen or not math.isfinite(maximum) or offset != 0 or damage != 0:
            raise RequestError("unsupported player modifier record")
        seen.add(code)


class Worker:
    def __init__(self, probe):
        self.probe = probe
        self.commands = {}
        self.player = None
        if probe.report["sha256"] == AAV_SHA256:
            check_patches(probe)
            self.player = PlayerCommand(probe)
        else:
            if (probe.callbacks or probe.report["listeners"] or probe.overrides() or probe.custom_command_metadata
                    or any(i in (1, 4, 6, 7) for i in probe.report["interfaces_requested"])):
                raise ProbeError("generic plugins must use plain commands without extender interfaces, "
                                 "callbacks, overrides, or custom command metadata")
        names = set()
        for opcode, (command, _, execute) in sorted(probe.commands.items()):
            if self.player:
                if opcode not in AAV_COMMANDS:
                    continue
                kind = AAV_COMMANDS[opcode]
            elif command["requires_reference"] or command["parameter_count"] or command["return_type"]:
                raise ProbeError("generic plugins must expose only zero-argument reference-free numeric commands")
            else:
                kind = "ZERO"
            if opcode < probe.opcode_base:
                raise ProbeError("opcode below the plugin's base")
            if not any(start <= execute < end for start, end in probe.text_ranges):
                raise ProbeError("unsupported guest command entry point")
            if not IDENTIFIER.fullmatch(command["name"]) or (command["alias"] and not IDENTIFIER.fullmatch(command["alias"])):
                raise ProbeError("invalid command name or alias")
            for name in (command["name"], command["alias"]):
                if name and name.casefold() in names:
                    raise ProbeError("duplicate command name or alias")
                names.add(name.casefold())
            self.commands[opcode] = (command["name"], command["alias"], kind)
        if not 0 < len(self.commands) <= MAX_COMMANDS:
            raise ProbeError("plugin has no supported commands or exceeds worker limits")

    def handshake(self):
        plugin = self.probe.report["plugin"]
        name = plugin["name"]
        if not name.isascii() or not name.isprintable() or not 0 < len(name) <= 127 or name.strip() != name:
            raise ProbeError("invalid plugin name")
        if plugin["info_version"] != 1:
            raise ProbeError("unsupported PluginInfo version")
        print("READY", name, plugin["version"], self.probe.opcode_base, sep="\t")
        for opcode, fields in self.commands.items():
            print("CMD", opcode, *fields, sep="\t")
        print("END", flush=True)

    def call(self, fields):
        opcode = integer(fields[1])
        if opcode not in self.commands:
            raise RequestError("unknown or unsupported command opcode")
        kind = self.commands[opcode][2]
        if kind == "ZERO" and len(fields) == 2:
            result = self.probe.execute_zero(opcode)
        elif kind in ("AAV_MOD", "AAV_TOKEN_MOD"):
            token_call = kind == "AAV_TOKEN_MOD"
            if len(fields) != (6 if token_call else 5):
                raise RequestError("wrong argument count")
            player_id, code = integer(fields[2]), integer(fields[-2])
            if player_id != 0x14 or code not in STATIC_CODES:
                raise RequestError("expected player form 20 and static actor value 256 through 2047")
            token_id = integer(fields[3]) if token_call else None
            if token_call and (not 0 < token_id < 0xFF000000 or token_id == player_id):
                raise RequestError("expected a file-backed MISC token form ID")
            if len(fields[-1]) > 64 or not FLOAT.fullmatch(fields[-1]):
                raise RequestError("invalid decimal modifier")
            delta = float(fields[-1])
            if not math.isfinite(delta) or abs(delta) > 3.4028234663852886e38:
                raise RequestError("modifier exceeds the finite float32 range")
            result = self.player.run(code, delta, token_id=token_id)
        else:
            raise RequestError("wrong argument count")
        if not math.isfinite(result):
            raise ProbeError("guest returned a nonfinite command result")
        return f"VALUE\t{result!r}"

    def request(self, fields):
        callbacks = self.probe.callbacks
        if fields[0] == "CALL" and len(fields) >= 2:
            return self.call(fields)
        if fields == ["NEW"]:
            if "new_game" in callbacks:
                self.probe.call("NewGame", callbacks["new_game"], [0])
            return "OK"
        if fields == ["SAVE"]:
            self.probe.begin_save()
            if "save" in callbacks:
                self.probe.call("SaveGame", callbacks["save"], [0])
            records = self.probe.saved_records
            if self.player:
                validate_player_records(records)
            return "DATA\t" + b"".join(RECORD.pack(k, v, len(d)) + d for k, v, d in records).hex()
        if len(fields) == 2 and fields[0] == "LOAD":
            records = unpack_records(fields[1])
            if self.player:
                validate_player_records(records)
            if "load" in callbacks:
                self.probe.begin_read(records)
                try:
                    self.probe.call("LoadGame", callbacks["load"], [0])
                finally:
                    self.probe.begin_read([])
            elif records:
                raise RequestError("the plugin has no load callback")
            return "OK"
        raise RequestError("unknown request or wrong argument count")


def error_response(exc):
    message = str(exc).encode("ascii", "backslashreplace").decode("ascii")
    print("ERR\t" + "".join(c if c.isprintable() else " " for c in message)[:512], flush=True)


def main():
    try:
        if len(sys.argv) != 3:
            raise RequestError("expected worker.py DLL plugin-handle")
        handle = integer(sys.argv[2])
        if handle in (0, 0xFFFFFFFF):
            raise RequestError("expected a valid nonzero plugin handle")
        with load_guest(Path(sys.argv[1]), 22, new_report(), handle=handle, live=True) as probe:
            if probe is None:
                raise ProbeError("OBSEPlugin_Query rejected the game")
            worker = Worker(probe)
            worker.handshake()
            while raw := sys.stdin.buffer.readline(MAX_LINE + 1):
                if len(raw) > MAX_LINE or not raw.endswith(b"\n"):
                    raise RequestError("request exceeds line limit or lacks newline")
                try:
                    fields = raw.removesuffix(b"\n").removesuffix(b"\r").decode("ascii").split("\t", 5)
                    print(worker.request(fields), flush=True)
                except (RequestError, UnicodeDecodeError) as exc:
                    error_response(exc)
                # The pinned emulator records each run for offline reporting.
                # Live callers already consumed the result; retain only the
                # current one so repeated commands don't grow the run history.
                del probe.se.emu.runs[:-1]
                del probe.se.emu.profiler.runs[:-1]
        return 0
    except Exception as exc:
        error_response(exc)
        return 1


if __name__ == "__main__":
    sys.exit(main())
