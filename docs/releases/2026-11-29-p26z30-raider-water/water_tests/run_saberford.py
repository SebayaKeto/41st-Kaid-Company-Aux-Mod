r"""Saber / Raider fording engine run (Aux Updater, 29 Nov 2026; Miran "Yes, build and test"), ONLY on an Omnibus BOX OK and with
Miran's client closed. Own PIDs only (review_boot --stop). Copied from build6/run_build6.py.
Aux = TESTONLY folder (P26z28 hard links + FST_Saber_Handling maxFordingDepth=2) or, with "live", the live P26z28 folder (control).
probe: server + ONE client, probe/SaberFord.fst_suddra (8 runs), waits for 'SFORD done' (1200 s), winshots every 15 s, --stop.
usage: run_saberford.py probe|plan HARD_END(HH:MM) live   (live P26z28 Aux + @KAID_FordTest variants: 18 runs, ~25 min)   writes verdict_<mode>[_live].json"""
import json, re, shutil, subprocess, sys, time
from pathlib import Path
MODE, HARD_END = sys.argv[1], sys.argv[2]
LIVE_BASE = len(sys.argv) > 3 and sys.argv[3] == 'live'  # baseline: the same probe on the live P26z27 Aux (old Gozanti values, no V-Wing)
TAG = MODE + ('_live' if LIVE_BASE else '')
HERE = Path(r'D:/AuxUpdater/saber_water')
PROBE = HERE / 'probe' / 'SaberFord.fst_suddra'
AUX = r'C:\Users\Miran\Downloads\Steam-aux-TESTONLY-20261129-saberford-NOT-A-RELEASE\@41st_Kaid_Aux_Release'
if LIVE_BASE: AUX = r'C:\Users\Miran\Downloads\Steam-aux-release-20261129-P26z30-raider-water\@41st_Kaid_Aux_Release'
Z24_AUX = r'C:\Users\Miran\Downloads\Steam-aux-release-20261125-P26z24-qol-thirra11-menufix\@41st_Kaid_Aux_Release'
RB = r'D:/Codex/Mapmaking_Omnibus_Production/review/review_boot.py'
PY313 = r'C:/Users/Miran/AppData/Local/Programs/Python/Python313/python.exe'
PY310 = r'C:/Users/Miran/AppData/Local/Programs/Python/Python310/python.exe'
BASE_SRPT = Path(r'C:/ReviewSessions/P26z27Probe-20261128-113831/server/arma3server_x64_2026-11-28_11-38-31.rpt')
NOWIN = 0x08000000
KEYS = ('saber', 'sabre', 'raider', 'sford', 'fst_suddra', 'fst_saber_handling')
sys.path.insert(0, r'D:/AuxUpdater/clickfix/menustall'); import relaunch_on_marker as rom
def log(*a):
    s = time.strftime('%H:%M:%S ') + TAG + ' ' + ' '.join(str(x) for x in a); print(s, flush=True)
    with open(HERE / 'run.log', 'a', encoding='utf-8') as f: f.write(s + '\n')
mods = [m for m in Path(r'D:/AuxUpdater/qol24/modlist_71.txt').read_text(encoding='utf-8').strip().split(';') if m]
assert len(mods) == 71 and mods.count(Z24_AUX) == 1, 'modlist_71 does not hold the P26z24 Aux'
mods = [AUX if m == Z24_AUX else m for m in mods]
assert all(Path(m).is_dir() for m in mods)
FORDTEST = r'D:\AuxUpdater\saber_water\@KAID_FordTest_v4'
assert Path(FORDTEST, 'addons', 'KAID_FordTest.pbo').is_file()
mods = mods + [FORDTEST]  # test-only variant classes (no C: staging; run with 'live')
ml = HERE / ('modlist_71_%s.txt' % ('p26z28live' if LIVE_BASE else 'saberford')); ml.write_text(';'.join(mods), encoding='utf-8')
empty = Path(r'D:/AuxUpdater/qol24/@P26z24_TerrainInAux'); assert empty.is_dir() and not any((empty / 'addons').iterdir())
assert (PROBE / 'initPlayerLocal.sqf').is_file() and (PROBE / 'mission.sqm').is_file()
if MODE == 'plan': print('PLAN OK', len(mods), 'mods'); sys.exit()
assert MODE == 'probe'
import datetime as _dt
_h, _m = map(int, HARD_END.split(':')); _n = _dt.datetime.now()
_d = _n.replace(hour=_h, minute=_m, second=0, microsecond=0)
if _d <= _n: _d += _dt.timedelta(days=1)
DEADLINE = _d.timestamp() - 300  # 5 min margin to close everything
assert time.time() < DEADLINE and DEADLINE - time.time() < 6 * 3600, 'past hard end'
left = lambda: DEADLINE - time.time()
def servers():
    out = subprocess.run(['tasklist', '/FI', 'IMAGENAME eq arma3server_x64.exe', '/FO', 'CSV', '/NH'], capture_output=True, text=True, creationflags=NOWIN).stdout
    return [l for l in out.splitlines() if 'arma3server_x64' in l.lower()]
if rom.arma_clients() or servers(): sys.exit('REFUSED: Arma running %s %s' % (rom.arma_clients(), servers()))
NAME = 'SF' + MODE.capitalize() + ('Live' if LIVE_BASE else ''); t0 = time.time(); shots = HERE / ('winshot_' + TAG)
p = subprocess.Popen([PY313, RB, '--name', NAME, '--mission', str(PROBE), '--terrain-mod', str(empty), '--port', '4594', '--modlist', str(ml)],
                     stdout=open(HERE / ('boot_%s.out' % TAG), 'w'), stderr=subprocess.STDOUT, creationflags=NOWIN)
run = None
for _ in range(120):
    time.sleep(2)
    c = [q for q in Path(r'C:/ReviewSessions').glob(NAME + '-*') if q.stat().st_ctime >= t0 - 2 and (q / 'session.json').is_file()]
    if c: run = max(c, key=lambda q: q.stat().st_ctime); break
if not run: log('no run folder'); sys.exit(5)
log('run', run)
def srpt():
    r = sorted((run / 'server').glob('*.rpt')); return r[-1] if r else None
v = {'run': str(run)}
ws = None
try:
    if MODE == 'load':
        ok = False; end = time.time() + 240
        while time.time() < end and left() > 0:
            time.sleep(4); f = srpt()
            if f and 'Connected to Steam servers' in f.read_text(encoding='utf-8', errors='replace'): ok = True; time.sleep(10); break
        v['server_up'] = ok
    else:
        ws = subprocess.Popen([PY310, r'D:/AuxUpdater/clickfix/winshot_after.py', str(run), str(shots), '--every', '15', '--after', '120', '--max', '1500'],
                              stdout=open(HERE / ('winshot_%s.out' % TAG), 'w'), stderr=subprocess.STDOUT, creationflags=NOWIN, cwd=r'D:/AuxUpdater/clickfix')
        boot = rom.boot_client(run, window=True, when_ready=True, retries=2, join_timeout=400, hard_end=None)
        log('client boot:', boot['result'])
        crpt = boot['attempts'][-1]['client_rpt'] if boot['attempts'] else None
        done = False
        if boot['exit'] == 0 and crpt:
            end = time.time() + 1700
            while time.time() < end and left() > 0:
                time.sleep(5)
                txt = Path(crpt).read_text(encoding='utf-8', errors='replace')
                if 'SFORD done' in txt: done = True; time.sleep(5); break
                fps = [int(x) for x in re.findall(r'SFORD fps=(\d+)', txt)]
                if len(fps) >= 2 and max(fps[-2:]) < 20: log('FPS STOP: last fps', fps[-4:]); v['fps_stop'] = fps[-4:]; break
        log('probe done' if done else 'probe NOT done', crpt)
        v.update({'client_boot': boot, 'client_rpt': crpt, 'probe_done': done})
finally:
    r = subprocess.run([PY313, RB, '--stop', '--run', str(run)], capture_output=True, text=True, creationflags=NOWIN); log('stop:', r.stdout.strip().replace('\n', ' | '))
    for proc in [p] + ([ws] if ws else []):
        try: proc.wait(timeout=60)
        except Exception: pass
strip = lambda l: re.sub(r'^\s*\d+:\d+:\d+\s*', '', l).strip()
f = srpt(); sl = f.read_text(encoding='utf-8', errors='replace').splitlines() if f else []
(HERE / 'logs').mkdir(exist_ok=True)
if f: shutil.copy2(f, HERE / 'logs' / ('server_%s_%s' % (TAG, f.name)))
base_w = sum('Warning Message' in l for l in BASE_SRPT.read_text(encoding='utf-8', errors='replace').splitlines()) if BASE_SRPT.is_file() else None
v['server_rpt'] = str(f)
v['server_warning_boxes'] = sum('Warning Message' in l for l in sl); v['baseline_server_warning_boxes'] = base_w
v['server_bad'] = [strip(l) for l in sl if any(k in l.lower() for k in KEYS) and any(w in l for w in ('Warning', 'Error', 'error', 'No entry', 'Undefined', 'Cannot', 'missing', 'not found'))][:20]
v['server_warning_lines'] = [strip(l) for l in sl if 'Warning Message' in l][:10]
if MODE == 'probe':
    crpt = v.get('client_rpt'); cl = Path(crpt).read_text(encoding='utf-8', errors='replace').splitlines() if crpt else []
    if crpt: shutil.copy2(crpt, HERE / 'logs' / Path(crpt).name)
    v['probe'] = [strip(l) for l in cl if 'SFORD' in l]
    st = next((i for i, l in enumerate(cl) if 'Starting mission' in l), len(cl))
    v['client_warning_boxes'] = sum('Warning Message' in l for l in cl)
    v['client_script_errors_after_start'] = sum('Error in expression' in l for l in cl[st:])
    v['client_bad'] = [strip(l) for l in cl if any(k in l.lower() for k in KEYS) and any(w in l for w in ('Warning', 'Error', 'error', 'No entry', 'Undefined', 'Cannot', 'missing', 'not found'))][:25]
    v['client_errors_sample'] = [strip(l) for l in cl[st:] if 'Error' in l][:15]
    v['winshots'] = str(shots)
(HERE / ('verdict_%s.json' % TAG)).write_text(json.dumps(v, indent=1, default=str), encoding='utf-8')
log('VERDICT written', {k: v[k] for k in v if k in ('server_up', 'probe_done', 'server_warning_boxes', 'baseline_server_warning_boxes', 'client_warning_boxes', 'client_script_errors_after_start')},
    'server_bad', len(v['server_bad']), 'client_bad', len(v.get('client_bad', [])))
for l in v.get('probe', []): print(l)
