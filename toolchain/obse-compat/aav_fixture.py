"""Guest-only exercise for the unmodified AddActorValues v1.0 game DLL."""

import math
import struct


PAGE_SIZE = 4096
SENTINEL = 0xCC
MOD_AV_FLOAT_MAX = 0x65E260
GET_PLAYER_AV_MODIFIER = 0x65D270
AV_CODE = 256
STATIC_CODES = range(0x100, 0x800)
RECORD_VERSION = 0x0100FF00
HEAD = int.from_bytes(b"HEAD", "big")
PCAV = int.from_bytes(b"PCAV", "big")

# Retail 1.2.0416 addresses from RSH/GameObjects/AVHooks.cpp and
# RSH/GameForms/AVToken.cpp in the supplied source. Each page starts empty
# apart from the sentinel. The code installed at each site comes from the DLL.
CALLS = (
    0x65BE2E, 0x65BE4B, 0x65CC0D, 0x65CC41, 0x51A5E2,
    0x5E7EFE, 0x5E81B9, 0x658D2E, 0x647351, 0x4B45AA,
)
JUMPS = (
    0x65E030, 0x65E110, MOD_AV_FLOAT_MAX, 0x65E1C0, 0x65E3EE,
    0x65E330, 0x65E55A, 0x65E4BC, GET_PLAYER_AV_MODIFIER, 0x65C2A7,
    0x565CC0, 0x5EAD50, 0x5DAB43, 0x5E2278, 0x5E22C7, 0x5E231B,
    0x5E2345, 0x56A9B6,
)
# Direct instruction edits, given as address and expected write length.
INLINE_EDITS = {
    0x666A70: 1, 0x65C010: 7, 0x65C170: 2, 0x65CB39: 2,
    0x65CA99: 2, 0x65C8F8: 9, 0x65C9B9: 5, 0x65D11C: 4,
    0x5EAD1D: 2,
    **{0x65CD8E + i * 0x33: 4 for i in range(18)},
}
SITE_LENGTHS = {**dict.fromkeys(CALLS + JUMPS, 5), **INLINE_EDITS}
PAGES = sorted({addr & ~(PAGE_SIZE - 1) for addr in SITE_LENGTHS})


def prepare_aav(probe):
    """Reserve the exact synthetic guest pages before Query/Load."""
    for page in PAGES:
        actual = probe.se.mem_alloc(PAGE_SIZE, base=page, tag="aav.retail_fixture")
        if actual != page:
            raise RuntimeError(f"AAV fixture page {page:#010x} unavailable, got {actual:#010x}")
        probe.se.mem_write(page, bytes([SENTINEL]) * PAGE_SIZE)


def check_patches(probe):
    ranges = []
    for page in PAGES:
        contents = bytearray(probe.se.mem_read(page, PAGE_SIZE))
        for address, length in sorted(SITE_LENGTHS.items()):
            offset = address - page
            if not 0 <= offset < PAGE_SIZE:
                continue
            data = contents[offset:offset + length]
            if address in INLINE_EDITS:
                # The documented inline edit bytes never contain the sentinel.
                if SENTINEL in data:
                    raise RuntimeError(f"Incomplete AAV inline edit at {address:#010x}")
            else:
                opcode = 0xE8 if address in CALLS else 0xE9
                target = (address + 5 + struct.unpack_from("<i", data, 1)[0]) & 0xFFFFFFFF
                if data[0] != opcode or not any(lo <= target < hi for lo, hi in probe.text_ranges):
                    raise RuntimeError(f"Missing AAV transfer into the DLL at {address:#010x}")
            contents[offset:offset + length] = bytes([SENTINEL]) * length
            ranges.append({"address": f"0x{address:08x}", "length": length})
        if any(byte != SENTINEL for byte in contents):
            raise RuntimeError(f"Unexpected AAV writes on fixture page {page:#010x}")
    return ranges


def _save(probe, label, expected_pcav):
    probe.begin_save()
    probe.call(label, probe.callbacks["save"], [0])
    records = [(kind, version, bytes(data)) for kind, version, data in probe.saved_records]
    if not records:
        raise RuntimeError(f"{label}: missing AAV header")
    kind, version, header = records[0]
    if ((kind, version) != (HEAD, RECORD_VERSION) or len(header) != 32
            or not header.startswith(b"AddActorValues by JRoush\0")):
        raise RuntimeError(f"{label}: unexpected AAV header")
    expected = [(PCAV, RECORD_VERSION, expected_pcav)] if expected_pcav is not None else []
    if records[1:] != expected:
        raise RuntimeError(f"{label}: unexpected actor-value records {records[1:]!r}")
    return records


class PlayerCommand:
    """Guest views of a player and the file-backed MISC token in the current call."""

    # Compiled literal fields consumed by Script::ParseParameters and OBSE's
    # ExtractArgs implementation: count, integer tag/value, string, double tag/value.
    operands = struct.Struct("<HcIH3scd")
    token_operands = struct.Struct("<HcHH3scd")  # 'r', UInt16 referenced-object index
    cast_actor = (0xB03054, 0xB03070)  # TESObjectREFR -> Actor
    cast_player = (0xB03070, 0xB080A4)  # Actor -> PlayerCharacter

    def __init__(self, probe):
        self.probe = probe
        self.se = probe.se
        cmd, self.params, self.handler = probe.commands[0x4003]
        token_cmd, self.token_params, self.token_handler = probe.commands[0x4006]
        if token_cmd["alias"] != "ModAVModF" or token_cmd["parameter_count"] != 3:
            raise RuntimeError("missing ModAVModF registration")
        mirror, _ = probe.mirrors["ModAVModC"]
        if (cmd["alias"] != "ModAVModC" or cmd["parameter_count"] != 3
                or self.se.mem_read(mirror + 24, 4) != struct.pack("<I", self.handler)):
            raise RuntimeError("ModAVModC registration and its original OBSE opcode disagree")
        vtable = probe.blob(bytes(0x294) + struct.pack("<I", MOD_AV_FLOAT_MAX))
        self.player = probe.blob(struct.pack("<I", vtable))
        self.data = probe.blob(bytes(max(self.operands.size, self.token_operands.size)))
        self.offset = probe.blob(bytes(4))
        self.result = probe.blob(bytes(8))
        self.trace = []
        # The host checks the object's actual TES4 type, flags and value before
        # sending its ID and code. Mirror the fields the guest DLL reads;
        # this temporary token is never inserted into its global token table.
        get_type = probe.gate("MISC::GetFormType", 0, self.token_type)
        token_vtable = probe.blob(bytes(0x70) + struct.pack("<I", get_type))
        token = bytearray(0x68)
        struct.pack_into("<IB3xI", token, 0, token_vtable, 0x1B, 0xC0)
        self.token = probe.blob(bytes(token))

        # These entries represent the two missing engine services. Unknown
        # addresses on the two synthetic pages encounter a breakpoint.
        for addr, name, argc, fn in ((0x4FAE80, "ExtractArgs", 10, self.extract),
                                     (0x9832E6, "DynamicCast", 5, self.cast)):
            base = addr & ~(PAGE_SIZE - 1)
            if self.se.mem_alloc(PAGE_SIZE, base=base, tag="aav.engine_service") != base:
                raise RuntimeError(f"AAV engine service page unavailable at {base:#x}")
            self.se.mem_write(base, bytes([SENTINEL]) * PAGE_SIZE)
            gate = probe.gate(name, argc, fn)
            self.se.add_code_hook(lambda emu, pc, size, gate=gate: self.se.set_pc(gate), addr, addr)

        # Observe the installed DLL handlers, after the jumps on the fixture pages.
        entries = {"ModAVModC": self.handler, "ModAVModF": self.token_handler}
        for name, site in (("ModAVfMax", MOD_AV_FLOAT_MAX), ("GetPlayerAVModifier", GET_PLAYER_AV_MODIFIER)):
            displacement, = struct.unpack("<i", self.se.mem_read(site + 1, 4))
            entries[name] = (site + 5 + displacement) & 0xFFFFFFFF
        for name, addr in entries.items():
            self.se.add_code_hook(lambda emu, pc, size, name=name: self.trace.append(name), addr, addr)

    def token_type(self):
        if self.se.reg_read("ecx") != self.token:
            raise RuntimeError("unexpected GetFormType receiver")
        self.trace.append("GetFormType")
        return self.se.mem_read(self.token + 4, 1)[0]

    def extract(self, params, data, offset, player, container, script, events, code_out, name_out, value_out):
        frame = self.se.reg_read("ebp")
        if ((data, offset, player, container, script, events) !=
                (self.data, self.offset, self.player, 0, 0, 0)
                or (code_out, name_out, value_out) != (frame - 8, frame - 0x210, frame - 4)
                or self.se.mem_read(offset, 4) != bytes(4)):
            raise RuntimeError("unexpected AAV ExtractArgs invocation")
        if params not in (self.params, self.token_params):
            raise RuntimeError("unexpected AAV parameter table")
        token_call = params == self.token_params
        layout = self.token_operands if token_call else self.operands
        count, tag, operand, length, name, float_tag, delta = layout.unpack(self.se.mem_read(data, layout.size))
        if (count, length, name, float_tag) != (3, 3, b"max", b"z"):
            raise RuntimeError("unsupported AAV modifier operands")
        if token_call:
            if tag != b"r" or operand != 1:
                raise RuntimeError("unsupported AAV referenced object")
            # Represent the single resolved reference in this call's script context.
            operand = self.token
        elif tag != b"n" or operand not in STATIC_CODES:
            raise RuntimeError("unsupported AAV numeric operand")
        self.se.mem_write(code_out, struct.pack("<I", operand))
        self.se.mem_write(name_out, name + b"\0")
        self.se.mem_write(value_out, struct.pack("<f", delta))
        self.se.mem_write(offset, struct.pack("<I", layout.size))
        self.trace.append("ExtractArgs")
        return True

    def cast(self, source, displacement, from_type, to_type, is_reference):
        conversion = (from_type, to_type)
        if ((source, displacement, is_reference) != (self.player, 0, 0)
                or conversion not in (self.cast_actor, self.cast_player)):
            raise RuntimeError("Unsupported AAV RTTI cast")
        self.trace.append("cast Actor" if conversion == self.cast_actor else "cast PlayerCharacter")
        return self.player

    def run(self, code, delta, token_id=None):
        if code not in STATIC_CODES or not math.isfinite(delta) or abs(delta) > 3.4028234663852886e38:
            raise ValueError("expected a static custom actor value and a finite float32 delta")
        self.trace.clear()
        if token_id is None:
            alias, handler, params = "ModAVModC", self.handler, self.params
            args = self.operands.pack(3, b"n", code, 3, b"max", b"z", delta)
            path = [alias, "ExtractArgs"]
        else:
            if not 0 < token_id < 0xFF000000:
                raise ValueError("expected a file-backed MISC token form ID")
            alias, handler, params = "ModAVModF", self.token_handler, self.token_params
            self.se.mem_write(self.token + 0x0C, struct.pack("<I", token_id))
            self.se.mem_write(self.token + 0x64, struct.pack("<I", code))
            args = self.token_operands.pack(3, b"r", 1, 3, b"max", b"z", delta)
            path = [alias, "ExtractArgs", "GetFormType"]
        self.se.mem_write(self.data, args)
        self.se.mem_write(self.result, struct.pack("<d", float("nan")))
        self.se.mem_write(self.offset, bytes(4))
        success = self.probe.call(f"{alias} AV {code} max {delta:+}", handler, [
            params, self.data, self.player, 0, 0, 0, self.result, self.offset])
        value, = struct.unpack("<d", self.se.mem_read(self.result, 8))
        path.extend(["cast Actor", "ModAVfMax", "cast PlayerCharacter", "GetPlayerAVModifier"])
        if not success & 0xFF or not math.isfinite(value) or self.trace != path:
            raise RuntimeError(f"Unexpected {alias} execution, result={value}, trace={self.trace!r}")
        return value


def exercise_aav(probe):
    """Round-trip a custom player modifier through the registered callbacks."""
    ranges = check_patches(probe)
    expected = struct.pack("<Ifff", AV_CODE, 100.0, 0.0, 0.0)
    command = PlayerCommand(probe)
    increased = command.run(AV_CODE, 100.0)
    original = _save(probe, "Save increased max", expected)
    probe.call("New game clears player values", probe.callbacks["new_game"], [0])
    cleared = _save(probe, "Save after new game", None)
    probe.begin_read(original)
    probe.call("Reload saved player values", probe.callbacks["load"], [0])
    restored = _save(probe, "Save after reload", expected)
    subtracted = command.run(AV_CODE, -100.0)
    if (increased, subtracted) != (100.0, 0.0):
        raise RuntimeError("unexpected ModAVModC result")
    removed = _save(probe, "Save zeroed max", None)
    return {
        "guest_patch_pages": len(PAGES),
        "guest_patch_sites": len(ranges),
        "guest_patch_ranges": ranges,
        "player_actor_value": AV_CODE,
        "command": "ModAVModC",
        "command_results": [increased, subtracted],
        "command_trace_per_call": list(command.trace),
        "saved_pcav_hex": original[1][2].hex(),
        "restored_pcav_hex": restored[1][2].hex(),
        "pcav_records_after_new_game": len(cleared) - 1,
        "pcav_records_after_subtract": len(removed) - 1,
    }
