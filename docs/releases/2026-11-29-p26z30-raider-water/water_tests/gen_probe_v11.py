"""Writes probe/SaberFord.fst_suddra/initPlayerLocal.sqf from crossings.json (29 Nov 2026, Saber fording test, Miran "Yes, build and test";
Raider added on Miran's word "We need to make sure the Raider we have in the 41st can do fording too")."""
import json
from pathlib import Path
HERE = Path(r'D:/AuxUpdater/saber_water')
C = json.load(open(HERE / 'crossings.json'))
BANDS = [('W1', 0.55, 0.75), ('W2', 0.76, 0.95), ('D1', 1.30, 1.90)]
arr = ','.join('["%s",%s,%s,[%s]]' % (b, lo, hi, ','.join('[%d,%d,%d,%d]' % (*c['start'], *c['end']) for c in C[b])) for b, lo, hi in BANDS)
CLASSES = ['FST_Saber', 'KFT_Saber_Ford2', 'KFT_Saber_NoFloat', 'FST_Vehicle_Land_SabreAPC', 'KFT_Raider_NoFloat', 'KFT_Raider_Swim']
RUNS = [('W2', 'FST_Saber'), ('W2', 'KFT_Saber_NoFloat'), ('W2', 'FST_Vehicle_Land_SabreAPC'), ('D1', 'FST_Saber'), ('D1', 'KFT_Saber_NoFloat')]  # v11 on live P26z30
runs = ','.join('["%s","%s"]' % r for r in RUNS)
TEMPLATE = (HERE / 'probe_template_v11.sqf').read_text(encoding='utf-8')
sqf = TEMPLATE.replace('@@BANDS@@', arr).replace('@@RUNS@@', runs)
assert '@@' not in sqf
(HERE / 'probe' / 'SaberFord.fst_suddra' / 'initPlayerLocal.sqf').write_text(sqf, encoding='utf-8')
print(len(sqf), 'chars;', len(RUNS), 'runs')
