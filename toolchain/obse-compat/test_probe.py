"""Run with the probe's Python environment. Set AAV_DLL to include the original DLL."""

import json
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest


HERE = Path(__file__).resolve().parent


def find_x86_compiler():
    install = Path(os.environ.get("ProgramFiles(x86)", "")) / "Microsoft Visual Studio"
    vswhere = install / "Installer" / "vswhere.exe"
    if not vswhere.is_file():
        raise unittest.SkipTest("The test plugin requires the MSVC x86 tools")
    installation = subprocess.check_output([
        str(vswhere), "-latest", "-products", "*", "-requires",
        "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
        "-property", "installationPath", "-utf8",
    ], encoding="utf-8").strip()
    if not installation:
        raise unittest.SkipTest("No Visual Studio installation has the MSVC x86 tools")
    vc = Path(installation) / "VC"
    version = (vc / "Auxiliary/Build/Microsoft.VCToolsVersion.default.txt").read_text().strip()
    return vc / "Tools/MSVC" / version / "bin/Hostx64/x86/cl.exe"


def build_fixture(directory):
    directory = Path(directory).resolve()
    dll = directory / "fixture.dll"
    # The fixture needs no SDK headers, import libraries, or C runtime.
    subprocess.run([str(find_x86_compiler()), "/nologo", "/TC", "/O1", "/GS-", "/Zl", "/LD",
                    str(HERE / "command_fixture.c"), "/link", "/nodefaultlib",
                    "/entry:DllMain@12", "/machine:x86", "/out:" + str(dll)],
                   cwd=directory, check=True)
    return dll


class ProbeCase(unittest.TestCase):
    def probe(self, dll, *args, expected_exit=0):
        run = subprocess.run([sys.executable, str(HERE / "obse_probe.py"), str(dll), *args],
                             capture_output=True, text=True, timeout=90)
        self.assertEqual(run.returncode, expected_exit, run.stdout + run.stderr)
        return json.loads(run.stdout)


class CommandFixtureTest(ProbeCase):
    @classmethod
    def setUpClass(cls):
        directory = tempfile.TemporaryDirectory()
        cls.addClassCleanup(directory.cleanup)
        cls.dll = build_fixture(directory.name)

    def test_command_callback(self):
        for version, expected in [(22, 32.75), (19, 28.25)]:
            with self.subTest(version=version):
                report = self.probe(self.dll, "--obse-version", str(version),
                                    "--call-command", "ReadFixtureValue")
                self.assertEqual(report["status"], "load-returned")
                self.assertEqual(report["plugin"]["name"], "CompatibilityFixture")
                self.assertEqual(report["plugin"]["version"], 7)
                self.assertEqual(report["plugin"]["info_version"], 1)
                self.assertEqual([(c["name"], c["opcode"]) for c in report["commands"]],
                                 [("ReadFixtureValue", 0x2A00)])
                self.assertEqual(report["command_result"], expected)

    def test_rejected_query_skips_registration(self):
        report = self.probe(self.dll, "--obse-version", "18", expected_exit=1)
        self.assertEqual(report["status"], "query-rejected")
        self.assertEqual(report["commands"], [])


@unittest.skipUnless(os.environ.get("AAV_DLL"), "Set AAV_DLL to the original AddActorValues.dll")
class AddActorValuesTest(ProbeCase):
    def test_load_reaches_first_game_dependency(self):
        report = self.probe(os.environ["AAV_DLL"], expected_exit=1)
        self.assertEqual(report["status"], "blocked")
        self.assertIn("OBSEPlugin_Load: invalid_write at 0x0065e030", report["blocker"])
        self.assertEqual(len(report["commands"]), 14)
        self.assertCountEqual(report["overrides"], ["GetAVModC", "ModAVModC", "SetAVModC"])
        self.assertCountEqual(report["serialization_callbacks"], ["save", "load", "new_game"])
        self.assertEqual(report["messages_delivered"], [])

    def test_rejects_old_obse(self):
        report = self.probe(os.environ["AAV_DLL"], "--obse-version", "18", expected_exit=1)
        self.assertEqual(report["status"], "query-rejected")
        self.assertEqual(report["commands"], [])

    def test_aav_smoke(self):
        report = self.probe(os.environ["AAV_DLL"], "--aav-smoke")
        self.assertEqual(report["status"], "aav-smoke-passed")
        self.assertEqual(report["plugin"]["name"], "AddActorValues")
        self.assertEqual(report["plugin"]["version"], 0x0100FF00)
        self.assertEqual(report["commands"][0]["name"], "DumpActorValueC")
        self.assertEqual([c["opcode"] for c in report["commands"]], list(range(0x4000, 0x400E)))
        smoke = report["aav_smoke"]
        self.assertEqual(report["messages_delivered"], ["PostLoad", "PostPostLoad"])
        self.assertEqual(smoke["guest_patch_sites"], 55)
        self.assertEqual(smoke["command"], "ModAVModC")
        self.assertEqual(smoke["command_results"], [100.0, 0.0])
        expected_record = struct.pack("<Ifff", 256, 100.0, 0.0, 0.0).hex()
        self.assertEqual(smoke["saved_pcav_hex"], expected_record)
        self.assertEqual(smoke["restored_pcav_hex"], expected_record)
        self.assertEqual(smoke["pcav_records_after_new_game"], 0)
        self.assertEqual(smoke["pcav_records_after_subtract"], 0)


if __name__ == "__main__":
    unittest.main()
