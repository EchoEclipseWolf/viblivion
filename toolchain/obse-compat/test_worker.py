"""Persistent worker protocol and fresh-process AAV co-save round-trip tests."""

import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from types import SimpleNamespace
import unittest

from worker import HEAD, PCAV, RECORD, RECORD_VERSION, Worker
from obse_probe import ProbeError, load_guest, new_report
from test_probe import build_fixture


HERE = Path(__file__).resolve().parent


def conversation(dll, requests):
    result = subprocess.run([sys.executable, "-u", str(HERE / "worker.py"), str(dll), "77"],
                            input="\n".join(requests) + "\n", capture_output=True, text=True, timeout=120)
    if result.returncode:
        raise AssertionError(result.stdout + result.stderr)
    lines = result.stdout.splitlines()
    end = lines.index("END")
    return lines[:end], lines[end + 1:]


class PersistentCommandTest(unittest.TestCase):
    def test_zero_argument_command(self):
        with tempfile.TemporaryDirectory() as work:
            dll = build_fixture(work)
            metadata, replies = conversation(dll, [
                "CALL\t10752", "SAVE", "LOAD\t", "NEW", "CALL\t10752", "CALL\t1",
            ])
            with load_guest(dll, 22, new_report(), handle=77, live=True) as guest:
                worker = Worker(guest)
                worker.request(["CALL", "10752"])
                maps = len(guest.se.get_mem_maps())
                threads = len(guest.se.emu.get_current_process().threads)
                for _ in range(32):
                    self.assertEqual(worker.request(["CALL", "10752"]), "VALUE\t32.75")
                self.assertEqual(len(guest.se.get_mem_maps()), maps)
                self.assertEqual(len(guest.se.emu.get_current_process().threads), threads)
        self.assertEqual(metadata, ["READY\tCompatibilityFixture\t7\t10752",
                                    "CMD\t10752\tReadFixtureValue\t\tZERO"])
        self.assertEqual(replies[:5], ["VALUE\t32.75", "DATA\t", "OK", "OK", "VALUE\t32.75"])
        self.assertTrue(replies[5].startswith("ERR\t"))

    def test_incomplete_generic_profiles_are_rejected(self):
        command = dict(name="Scalar", alias="", requires_reference=False, parameter_count=0, return_type=0)
        for case in ("save", "listener", "table", "override", "parser", "second_command"):
            report = new_report()
            report.update(sha256="another-plugin", listeners=["OBSE"] if case == "listener" else [],
                          interfaces_requested=[6] if case == "table" else [])
            commands = {0x2a00: (command, 0, 123)}
            if case == "second_command":
                commands[0x2a01] = (dict(command, name="Other", requires_reference=True), 0, 124)
            probe = SimpleNamespace(report=report, commands=commands, opcode_base=0x2a00,
                                    text_ranges=[(100, 200)], custom_command_metadata=case == "parser",
                                    callbacks={"save": 456} if case == "save" else {},
                                    overrides=lambda: ["GetAVModC"] if case == "override" else [])
            with self.subTest(case=case), self.assertRaises(ProbeError):
                Worker(probe)


@unittest.skipUnless(os.environ.get("AAV_DLL"), "Set AAV_DLL to the original AddActorValues.dll")
class PersistentPlayerTest(unittest.TestCase):
    def test_round_trip_in_fresh_worker(self):
        dll = os.environ["AAV_DLL"]
        call = "CALL\t16387\t20\t"
        token_call = "CALL\t16390\t20\t16779268\t"  # example form xx000804 with slot 1
        metadata, replies = conversation(dll, [
            token_call + "256\t100.5", call + "2047\t2.5", "SAVE", "NEW", token_call + "256\t0",
        ])
        self.assertEqual(metadata, [
            f"READY\tAddActorValues\t{RECORD_VERSION}\t16384",
            "CMD\t16387\tModActorValueModC\tModAVModC\tAAV_MOD",
            "CMD\t16390\tModActorValueModF\tModAVModF\tAAV_TOKEN_MOD",
        ])
        self.assertEqual(replies[:2], ["VALUE\t100.5", "VALUE\t2.5"])
        self.assertEqual(replies[3:], ["OK", "VALUE\t0.0"])
        tag, payload = replies[2].split("\t")
        self.assertEqual(tag, "DATA")
        raw = bytes.fromhex(payload)
        self.assertEqual(RECORD.unpack_from(raw), (HEAD, RECORD_VERSION, 32))
        self.assertEqual(len(raw), 100)
        for pos, code, value in [(44, 256, 100.5), (72, 2047, 2.5)]:
            self.assertEqual(RECORD.unpack_from(raw, pos), (PCAV, RECORD_VERSION, 16))
            self.assertEqual(struct.unpack_from("<Ifff", raw, pos + 12), (code, value, 0., 0.))

        bad_head = RECORD.pack(HEAD, RECORD_VERSION, 512) + bytes(512)
        bad_code = raw[:56] + struct.pack("<I", 0x800) + raw[60:]
        unknown_type = raw[:44] + struct.pack("<I", int.from_bytes(b"ACAV", "big")) + raw[48:]
        _, replies = conversation(dll, [
            call + "2047\t0", "LOAD\t" + payload, token_call + "256\t-1.25",
            "LOAD\t" + bad_head.hex(), "LOAD\t" + bad_code.hex(), "LOAD\t" + unknown_type.hex(),
            "LOAD\t" + payload[:-2], "CALL\t16387\t21\t256\t500", call + "255\t1", call + "256\tnan",
            call + "256\t0", call + "2047\t-2.5", "NEW", call + "256\t0",
            "CALL\t16390\t20\t0\t256\t50", "CALL\t16390\t20\t4278192128\t256\t50",
            token_call + "2048\t50", call + "256\t100", token_call + "256\t-100", "SAVE",
        ])
        self.assertEqual(replies[:3], ["VALUE\t0.0", "OK", "VALUE\t99.25"])
        self.assertEqual([r.split("\t")[0] for r in replies[3:10]], ["ERR"] * 7)
        self.assertEqual(replies[10:14], ["VALUE\t99.25", "VALUE\t0.0", "OK", "VALUE\t0.0"])
        self.assertEqual([r.split("\t")[0] for r in replies[14:17]], ["ERR"] * 3)
        self.assertEqual(replies[17:19], ["VALUE\t100.0", "VALUE\t0.0"])
        self.assertEqual(bytes.fromhex(replies[19].split("\t")[1]), raw[:44])


if __name__ == "__main__":
    unittest.main()
