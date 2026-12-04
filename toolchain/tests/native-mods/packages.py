"""Exercise discovery, actual shared-library entry points, ordering and failure isolation."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

probe, framework, journal, failing, contract, optional_mod = map(Path, sys.argv[1:])
sdk = Path(__file__).resolve().parents[3] / 'sdk/native/examples'
provider = (sdk / 'framework/mod.ini').read_text()
consumer = (sdk / 'journal/mod.ini').read_text()


def run(packages, configs=None, args=()):
    with tempfile.TemporaryDirectory() as temp:
        stage = Path(temp)
        exe = Path(shutil.copy2(probe, stage))
        for directory, manifest, binary in packages:
            mod = stage / 'native-mods' / directory
            mod.mkdir(parents=True)
            (mod / 'mod.ini').write_text(manifest, encoding='utf-8')
            if configs and directory in configs:
                (mod / 'config.ini').write_text(configs[directory], encoding='utf-8')
            if binary:
                shutil.copy2(binary, mod / framework.name)
        # Discovery must follow the executable even when launched from elsewhere.
        return subprocess.run([str(exe), *args], check=True, text=True, capture_output=True).stdout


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
assert active(output, 'zz.contract') and 'save contract passed' in output, output

optional_manifest = 'id=aaa.addon\nversion=1.0\noptional=example.world-framework@1.1'
addon = ('addon', optional_manifest, optional_mod)
fw = ('framework', provider, framework)
for providers, mode in [
    ([fw], 'using framework'),
    ([], 'using fallback'),
    ([('framework', provider.replace('1.2', '1.0'), framework)], 'using fallback'),
    ([('framework', provider.replace('1.2', '2.0'), framework)], 'using fallback'),
    ([('framework', provider, failing)], 'using fallback'),
    ([('framework', provider + '\nrequires=missing@1.0', framework)], 'using fallback'),
    ([('framework', provider + '\nrequires=example.world-framework@1.0', framework)], 'using fallback'),
    ([('framework', provider + '\nrequires=aaa.addon@1.0', framework)], 'using fallback'),
    ([('framework', provider + '\noptional=aaa.addon@1.0', framework)], 'using framework'),
]:
    log = run([addon, *providers])
    assert active(log, 'aaa.addon') and mode in log, log
    if mode == 'using framework':
        assert log.index('example.world-framework: active') < log.index('aaa.addon: using framework'), log

log = run([('addon', optional_manifest + '\nrequires=example.world-framework@1.0', optional_mod), fw])
assert 'invalid or repeated manifest' in log and not active(log, 'aaa.addon'), log
log = run([addon, ('other', 'id=other\nversion=1.0', optional_mod)],
          {'addon': '# comment\n [probe] \n label = alpha=1 \n', 'other': '[probe]\nlabel=beta'})
assert 'aaa.addon: alpha=1' in log and 'other: beta' in log, log
for config in ['label=unscoped', '[probe]\nlabel=x\nlabel=y', '[Bad Section]']:
    log = run([addon, fw], {'addon': config})
    assert 'config.ini entry on line' in log and not active(log, 'aaa.addon') and active(log, 'example.world-framework'), log

both = [fw, ('journal', consumer, journal)]
assert 'health damage actor=' in run(both)
log = run(both, {'journal': '[events]\nlog_health_damage=false'})
assert 'world entry 1' in log and 'health damage actor=' not in log, log
log = run(both, args=['saves'])
assert 'visits in this save: 42' in log and 'record example.journal schema=2 bytes=2a000000' in log, log
assert 'preserving unreadable visit record' in log and 'record example.journal schema=9 bytes=ff00' in log, log
assert log.count('record absent schema=87 bytes=00ff') == 1 and 'record aborted' not in log, log
assert log.rstrip().endswith('empty world'), log
log = run([], args=['saves'])
assert 'record example.journal schema=1 bytes=29' in log and 'record absent schema=87 bytes=00ff' in log, log
print('Passed package discovery, dependency resolution, service access, config isolation, save migration and rollback.')
