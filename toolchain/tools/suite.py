# Benchmark suite: busy city cells, wilderness traversal and crowded interiors, at noon, uncapped.
#   python -I suite.py [--save NAME] [--res 1920x1080] [--profile] [--only city,travel,interior] [--set S:K=V ...]
import argparse, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import harness

HERE = os.path.dirname(os.path.abspath(__file__))
CITY = open(os.path.join(HERE, 'sweeps', 'tour_cells.txt')).read().strip()
INTERIOR = 'ICArenaSpectators;ICPalace01;ICElvenGardensTheKingandQueenTavern;ICTempleDistrictTheAllSaintsInn'
SCENARIOS = {
    'city': dict(turn=30, seconds=0, extra=[f'General:sHarnessTour={CITY}', 'General:fHarnessTourDwell=12'], stops=CITY.count(';') + 1, dwell=12),
    'travel': dict(turn=0, seconds=40, extra=['General:fHarnessMoveSpeed=1000']),
    'interior': dict(turn=30, seconds=0, extra=[f'General:sHarnessTour={INTERIOR}', 'General:fHarnessTourDwell=12'], stops=INTERIOR.count(';') + 1, dwell=12),
}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--save', default='')
    ap.add_argument('--res', default='1920x1080')
    ap.add_argument('--profile', action='store_true')
    ap.add_argument('--only', default='city,travel,interior')
    ap.add_argument('--set', action='append', default=[])
    ap.add_argument('--preset', default='', help='presets/<name>.txt (window-mode keys are skipped: the harness runs windowed)')
    ap.add_argument('--label', default='suite')
    ap.add_argument('--seed-pipelines', action='store_true',
                    help='record the Vulkan pipeline manifest from scratch and keep it as build/x64/pipelines.manifest')
    a = ap.parse_args()
    if a.preset:
        lines = open(os.path.join(HERE, 'presets', a.preset + '.txt')).read().splitlines()
        a.set = [l.strip() for l in lines if l.strip() and not l.startswith('#')
                 and not l.split('=')[0].endswith(('bFull Screen', 'iSize W', 'iSize H'))] + a.set
    save = a.save or os.path.splitext(sorted(os.listdir(os.path.join(harness.run_dir('x64'), 'Saves')))[0])[0]
    out = {}
    manifest = os.path.join(harness.run_dir('x64'), 'VkShaderCache', 'pipelines.manifest')
    if a.seed_pipelines and os.path.exists(manifest):
        os.remove(manifest)
    for name in a.only.split(','):
        sc = SCENARIOS[name]
        seconds = sc['seconds'] or sc['dwell'] * (sc['stops'] + 1) + 30 * sc['stops']
        sets = ['Display:iMaxFPS=0', 'General:fHarnessGameHour=12'] + sc['extra'] + a.set
        r = harness.run_retry('x64', save, seconds, sc['turn'], a.res, sets, f'{a.label}_{name}', 2.0, None, profile=a.profile)
        out[name] = r
        ph = {k: v.get('mean_ms') for k, v in r.get('phases', {}).items()}
        print(f"{name:9} {'ok' if r.get('clean_quit') else 'FAIL'}  avg {r.get('avg_fps')} fps  1% {r.get('low_1pct_fps')}  "
              f">33ms {r.get('hitches_over_33ms')}  max {r.get('max_frame_ms')} ms  "
              f"load {sum(s['load_s'] or 0 for s in r.get('tour', [])):.1f} s  mem {r.get('mem_private_max_mb')} MB private, {r.get('mem_peak_ws_mb')} MB peak WS, {r.get('mem_game_heap_mb')} MB game heap", flush=True)
        print('          phase ms: ' + '  '.join(f'{k} {v}' for k, v in ph.items()), flush=True)
        for n in r.get('notes', []):
            print('          ' + n, flush=True)
        for k, v in r.get('steady_innermost_pct', [])[:12]:
            print(f'          {v:5.1f}%  {k[:100]}')
    json.dump(out, open(os.path.join(harness.run_dir('x64'), 'results', f'{a.label}.json'), 'w'), indent=1, default=str)
    if a.seed_pipelines and os.path.exists(manifest):
        # Shipped with the build-time SPIR-V (build_x64.py copies it into build/x64/VkShaders).
        import shutil
        shutil.copy2(manifest, os.path.join(harness.X64_TREE, 'build', 'x64', 'pipelines.manifest'))
        print(f'pipeline manifest seeded: {os.path.getsize(manifest)} bytes')


if __name__ == '__main__':
    main()
