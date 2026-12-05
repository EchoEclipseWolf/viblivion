"""Exercise discovery, actual shared-library entry points, ordering and failure isolation."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

probe, framework, journal, failing, contract, optional_mod, replacement, actor_probe = map(Path, sys.argv[1:])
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

fw = ('framework', provider, framework)
alt_manifest = 'id=new.implementation\nversion=7.0\nprovides=example.world@1.2'
alt = ('replacement', alt_manifest, replacement)
# Same journal DLL and manifest. Only the service contract is shared between providers.
output = run([('journal', consumer, journal), alt])
assert 'new.implementation: active 7.0' in output and 'world entry 101, player 00000014' in output, output
output = run([('journal', consumer, journal), ('framework', provider.replace('version = 1.2', 'version = 0.4'), framework)])
assert 'world entry 1' in output, output

for packages, expected in [
    ([], 'missing'),
    ([('old', provider.replace('world@1.1', 'world@1.0'), framework)], 'found 1.0'),
    ([('other-major', alt_manifest.replace('world@1.2', 'world@2.0'), replacement)], 'missing'),
    ([('one', provider, framework), ('two', provider, framework)], 'duplicate id'),
    ([fw, alt], 'duplicate providers for example.world@1'),
    ([('cycle', provider + '\nrequires = example.journal@1.0', framework)], 'dependency cycle'),
    ([('broken', provider, failing)], 'initialization failed'),
    ([('missing-export', provider, optional_mod)], 'did not publish declared service'),
    ([('wrong-minor', provider.replace('world@1.1', 'world@1.2'), framework)], 'did not publish declared service'),
    ([('private-only', 'id=example.world-framework\nversion=1.2', framework)], 'missing'),
    ([('no-library', provider, None)], 'cannot load' if sys.platform == 'win32' else framework.name),
]:
    output = run([('addon', consumer, journal), ('independent', 'id=unrelated\nversion=1.0', optional_mod)] + packages)
    assert expected in output and active(output, 'unrelated'), output
    assert not active(output, 'example.journal') and 'world entry' not in output, output
    assert 'failed module received an event' not in output, output
    if expected == 'initialization failed':
        assert 'published before failure' in output, output

for bad in ['provides=oops', 'provides=svc@1.0\nprovides=svc@1.1',
            'requires_service=svc@1.0\noptional_service=svc@1.2', 'requires=oops']:
    output = run([('bad', 'id=bad\nversion=1.0\n' + bad, optional_mod), fw, ('addon', consumer, journal)])
    assert 'invalid or repeated manifest entry on line' in output and active(output, 'example.journal'), output

output = run([fw, ('another', 'id=another-provider\nversion=1.2', framework),
              ('contract', 'id=zz.contract\nversion=1.0\nrequires=example.world-framework@1.0\nrequires_service=example.world@1.1', contract)])
assert active(output, 'zz.contract') and 'save contract passed' in output, output

optional_manifest = 'id=aaa.addon\nversion=1.0\noptional_service=example.world@1.1'
addon = ('addon', optional_manifest, optional_mod)
for providers, mode in [
    ([fw], 'using framework'),
    ([alt], 'using framework'),
    ([], 'using fallback'),
    ([fw, alt], 'using fallback'),
    ([('framework', provider.replace('world@1.1', 'world@1.0'), framework)], 'using fallback'),
    ([('framework', alt_manifest.replace('world@1.2', 'world@2.0'), replacement)], 'using fallback'),
    ([('framework', provider, failing)], 'using fallback'),
    ([('framework', provider + '\nrequires_service=missing@1.0', framework)], 'using fallback'),
    ([('framework', provider + '\nrequires_service=example.world@1.1', framework)], 'using fallback'),
    ([('framework', provider + '\nrequires=aaa.addon@1.0', framework)], 'using fallback'),
    ([('framework', provider + '\noptional=aaa.addon@1.0', framework)], 'using framework'),
]:
    log = run([addon, *providers])
    assert active(log, 'aaa.addon') and f'aaa.addon: {mode}' in log, log
    if mode == 'using framework':
        assert log.index(': active ') < log.index('aaa.addon: using framework'), log

# The original ABI still resolves package dependencies and limits package-qualified access.
for key in ['requires', 'optional']:
    for package_version, visible in [('1.2', True), ('1.0', False), ('2.0', False)]:
        old = ('addon', f'id=aaa.addon\nversion=1.0\n{key}=example.world-framework@1.1', optional_mod)
        legacy_fw = provider.replace('version = 1.2', 'version = ' + package_version)
        log = run([old, ('framework', legacy_fw, framework)])
        assert ('package-qualified lookup succeeded' in log) == visible, log
        assert active(log, 'aaa.addon') == (visible or key == 'optional'), log
        assert 'using framework' not in log, log
log = run([addon, fw])
assert 'package-qualified lookup succeeded' not in log, log
log = run([('addon', optional_manifest + '\noptional=example.world-framework@2.0', optional_mod), fw])
assert 'aaa.addon: using framework' in log and 'package-qualified lookup succeeded' not in log, log

both_majors = ('addon', optional_manifest + '\nrequires_service=example.world@2.0', optional_mod)
v2 = ('v2', alt_manifest.replace('world@1.2', 'world@2.0'), replacement)
for providers in [[fw, v2], [('both', alt_manifest + '\nprovides=example.world@2.0', replacement)]]:
    log = run([both_majors, *providers])
    assert 'aaa.addon: using framework' in log and 'aaa.addon: using second major' in log, log
    log = run([addon, *providers])
    assert 'aaa.addon: using framework' in log and 'using second major' not in log, log

# Multiple dependencies from the same consumer to the same package must preserve the import's own minimum.
log = run([('addon', optional_manifest.replace('world@1.1','world@1.3') + '\nrequires=example.world-framework@1.0', optional_mod), fw])
assert active(log, 'aaa.addon') and 'aaa.addon: using fallback' in log, log
# Service dependencies alone can form a cycle, regardless of the providers' package IDs.
cycle_a = 'id=aaa\nversion=1.0\nprovides=a@1.0\nrequires_service=b@1.0'
cycle_b = 'id=bbb\nversion=1.0\nprovides=b@1.0\nrequires_service=a@1.0'
log = run([('aaa', cycle_a, optional_mod), ('bbb', cycle_b, optional_mod), fw])
assert 'required dependency cycle' in log and not active(log, 'aaa') and not active(log, 'bbb') and active(log, 'example.world-framework'), log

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
actor_manifest = 'id=actors.test\nversion=1.0\nrequires_service=viblivion.actors@1.0'
actor_package = ('actors', actor_manifest, actor_probe)
log = run([*both, actor_package], args=['actors'])
assert log.count('actor access checks passed') == 2 and 'checks failed' not in log, log
assert 'name="First actor" base=00000007 cell=00000100 health=75.50' in log, log
assert 'name="Second actor" base=00000007 cell=00000200 health=25.25' in log, log
assert 'previous snapshot name=First actor cell=00000100 health=75.50' in log, log
damage = next(line for line in log.splitlines() if 'health damage actor=' in line)
assert 'name=' not in damage, damage
log = run([*both, actor_package], args=['no-actors'])
assert active(log, 'example.journal') and not active(log, 'actors.test'), log
assert 'health damage actor=' in log and 'name=' not in log and 'missing' in log, log
for manifest in [actor_manifest.split('\nrequires_service')[0], actor_manifest.replace('@1.0', '@1.1')]:
    log = run([*both, ('actors', manifest, actor_probe)])
    assert not active(log, 'actors.test') and active(log, 'example.journal'), log
log = run([*both, actor_package,
           ('collision', 'id=collision\nversion=1.0\nprovides=viblivion.actors@1.0\nprovides=example.world@1.1', failing)])
assert 'service already provided by the game: viblivion.actors@1' in log, log
assert active(log, 'example.journal') and 'actor access checks passed' in log, log
print('Passed package, service, configuration, save and actor snapshot checks.')
