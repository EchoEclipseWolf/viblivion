"""Exercise discovery, actual shared-library entry points, ordering and failure isolation."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

probe, framework, journal, failing, contract = map(Path, sys.argv[1:])
sdk = Path(__file__).resolve().parents[3] / 'sdk/native/examples'
provider = (sdk / 'framework/mod.ini').read_text()
consumer = (sdk / 'journal/mod.ini').read_text()


def run(packages):
    with tempfile.TemporaryDirectory() as temp:
        stage = Path(temp)
        exe = Path(shutil.copy2(probe, stage))
        for directory, manifest, binary in packages:
            mod = stage / 'native-mods' / directory
            mod.mkdir(parents=True)
            (mod / 'mod.ini').write_text(manifest, encoding='utf-8')
            if binary:
                shutil.copy2(binary, mod / framework.name)
        # Discovery must follow the executable even when launched from elsewhere.
        return subprocess.run([str(exe)], check=True, text=True, capture_output=True).stdout


def active(log, name):
    return f'[native mods] {name}: active ' in log


assert not run([])
for first, second in [('00-addon', '99-framework'), ('99-addon', '00-framework')]:
    output = run([(first, consumer, journal), (second, provider, framework)])
    assert output.index('example.world-framework: active') < output.index('example.journal: active'), output
    assert 'world entry 1, player 00000014' in output, output

for packages, expected in [
    ([], 'missing'),
    ([('old', provider.replace('1.2', '1.0'), framework)], 'found 1.0'),
    ([('other-major', provider.replace('1.2', '2.0'), framework)], 'found 2.0'),
    ([('one', provider, framework), ('two', provider, framework)], 'duplicate id'),
    ([('cycle', provider + '\nrequires = example.journal@1.0', framework)], 'dependency cycle'),
    ([('broken', provider, failing)], 'initialization failed'),
    ([('no-library', provider, None)], 'cannot load' if sys.platform == 'win32' else framework.name),
]:
    independent = provider.replace('example.world-framework', 'unrelated')
    output = run([('addon', consumer, journal), ('unrelated', independent, framework)] + packages)
    assert expected in output and active(output, 'unrelated'), output
    assert not active(output, 'example.journal') and 'world entry' not in output, output
    assert 'failed module received an event' not in output, output
    if expected == 'initialization failed':
        assert 'published before failure' in output, output

output = run([('bad', 'id=bad\nversion=1.0\nrequires=oops', framework),
              ('extra', provider, framework), ('addon', consumer, journal)])
assert 'line 3' in output and active(output, 'example.journal'), output
output = run([('framework', provider, framework),
              ('another', provider.replace('example.world-framework', 'another-provider'), framework),
              ('contract', 'id=zz.contract\nversion=1.0\nrequires=example.world-framework@1.0', contract)])
assert active(output, 'zz.contract'), output
print('Passed empty discovery, both directory orders, version checks, missing and duplicate providers, cycles, failed init, missing library and malformed manifest.')
