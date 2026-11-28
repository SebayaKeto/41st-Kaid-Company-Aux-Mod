r"""Bacta Tank rule v2 (Aux Updater, 28 Nov 2026). Miran typed in the Aux chat 28 Nov: "Bacta shouldnt work if youre uncon/downed".
41st_Medical.pbo config.cpp, ACE_medical_treatment_actions >> FST_Bacta_Tank only:
  - condition: v1 (P26z25, Miran 25 Nov via the Omnibus "Bandaged, even if down") = alive + bleeding stopped + medic still.
               v2 = alive + AWAKE (ACE_isUnconscious false) + all bleeding stopped + medic still. Still no vitals check.
  - treatmentLocations = 0 (anywhere) kept from v1.
Source = the live P26z26 41st_Medical (87945d72). Checks: exactly 1 replacement each; dupscope 0; CfgConvert -bin/-txt read-back;
only config.cpp differs. usage: make_bacta27.py OUTDIR"""
import hashlib, json, subprocess, sys, tempfile
from pathlib import Path
sys.path.insert(0, r'D:/AuxUpdater/gulfix'); import replace_entries as r
CFGC = r'C:/Program Files (x86)/Steam/steamapps/common/Arma 3 Tools/CfgConvert/CfgConvert.exe'
SRC = Path(r'C:/Users/Miran/Downloads/Steam-aux-release-20261127-P26z26-thirra13/@41st_Kaid_Aux_Release/Addons/41st_Medical.pbo')
SRC_SHA = json.loads(Path(r'D:/AuxUpdater/bacta25/out/bacta25_build.json').read_text(encoding='utf-8'))['41st_Medical']['pbo_sha256']
OUT = Path(sys.argv[1]); assert not OUT.exists(); OUT.mkdir(parents=True)
src = SRC.read_bytes(); assert hashlib.sha256(src).hexdigest() == SRC_SHA, 'source is not the live P26z26 41st_Medical (87945d72)'
props, ents, hv = r.parse(src)
idx = [i for i, e in enumerate(ents) if e[0].lower() == b'config.cpp']; assert len(idx) == 1
cfg = ents[idx[0]][2]
SQ = b"'"
OLD = b'condition = "alive _patient && {(_patient getVariable [' + SQ + b'ace_medical_woundBleeding' + SQ + b', 0]) == 0} && {speed _medic < 1}";'
NEW = (b'condition = "alive _patient && {!(_patient getVariable [' + SQ + b'ACE_isUnconscious' + SQ + b', false])} && '
       b'{(_patient getVariable [' + SQ + b'ace_medical_woundBleeding' + SQ + b', 0]) == 0} && {speed _medic < 1}";')
OLDC = b'// Miran 25 Nov "Bandaged, even if down": living patient, conscious or unconscious, all bleeding stopped, medic standing still.'
NEWC = b'// Miran 28 Nov "Bacta shouldnt work if youre uncon/downed": living, AWAKE patient, all bleeding stopped, medic standing still (no vitals check).'
assert cfg.count(OLD) == 1, 'v1 condition not found exactly once'
assert cfg.count(OLDC) == 1, 'v1 comment not found exactly once'
cfg2 = cfg.replace(OLD, NEW).replace(OLDC, NEWC)
with tempfile.TemporaryDirectory() as td:
    t = Path(td) / 'config.cpp'; t.write_bytes(cfg2)
    d = subprocess.run([sys.executable, r'D:/AuxUpdater/tools/dupscope.py', str(t)], capture_output=True, text=True); assert d.returncode == 0, d.stdout
    c = subprocess.run([CFGC, '-bin', '-dst', str(Path(td) / 'config.bin'), str(t)], capture_output=True, text=True); assert c.returncode == 0, (c.stdout, c.stderr)
    c2 = subprocess.run([CFGC, '-txt', '-dst', str(Path(td) / 'back.cpp'), str(Path(td) / 'config.bin')], capture_output=True, text=True); assert c2.returncode == 0
    back_txt = (Path(td) / 'back.cpp').read_bytes()
    assert b'treatmentLocations=0;' in back_txt.replace(b' ', b'') and b'ACE_isUnconscious' in back_txt
e = ents[idx[0]]; ents[idx[0]] = [e[0], [e[1][0], len(cfg2), e[1][2], e[1][3], len(cfg2)], cfg2]
pbo = r.build(props, ents, hv)
dst = OUT / '41st_Medical.pbo'; dst.write_bytes(pbo)
p2, back, hv2 = r.parse(dst.read_bytes())
assert p2 == props and [(b[0], b[2]) for b in back] == [(x[0], x[2]) for x in ents]
_, orig, _ = r.parse(src)
diff = [o[0].decode() for o, b in zip(orig, back) if o[2] != b[2]]; assert diff == ['config.cpp'], diff
(OUT / 'config.cpp.patched').write_bytes(cfg2)
rep = {'41st_Medical': {'src_sha256': SRC_SHA, 'pbo_bytes': len(pbo), 'pbo_sha256': hashlib.sha256(pbo).hexdigest(), 'changed_entries': diff,
                        'cfg_bytes_before': len(cfg), 'cfg_bytes_after': len(cfg2)}}
(OUT / 'bacta27_build.json').write_text(json.dumps(rep, indent=2), encoding='utf-8'); print(json.dumps(rep))
