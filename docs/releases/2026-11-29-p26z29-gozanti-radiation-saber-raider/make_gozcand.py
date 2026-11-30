r"""Gozanti spotting candidate (29 Nov 2026, Miran: "Yes, build candidate"). TEST ONLY.
41st_Vehicles.pbo = live P26z28 copy with ONE entry changed, Gozanti_WIP\config.cpp, class FST_Gozanti_WIP:
  camouflage 10.4 -> 100 (aircraft value; build 5 value that gave Vulture knowsAbout 4 at t10) + visualTargetSize = 1 (build 5).
Every other Bees value kept (cost 1e8, radar/IR 1.82, threat {0.9,1,1}). Read-back: all other entries byte-identical (replace_entries.main).
dupscope 0 + CfgConvert -bin must pass. Never touches the live folder."""
import sys, subprocess, hashlib, json
from pathlib import Path
sys.path.insert(0, r'D:/AuxUpdater/gulfix'); import replace_entries as r
LIVE = Path(r'C:/Users/Miran/Downloads/Steam-aux-release-20261129-P26z28-vwing-gozanti-armor/@41st_Kaid_Aux_Release/Addons/41st_Vehicles.pbo')
CFGC = r'C:/Program Files (x86)/Steam/steamapps/common/Arma 3 Tools/CfgConvert/CfgConvert.exe'
HERE = Path(r'D:/AuxUpdater/gozcand'); OUT = HERE / 'build'; OUT.mkdir(exist_ok=True)
props, ents, hv = r.parse(LIVE.read_bytes())
e = [e for e in ents if e[0] == b'Gozanti_WIP\config.cpp'][0]
old = e[2].decode('latin-1')
A = '        camouflage = 10.4;\r\n'
assert old.count(A) == 1 and 'visualTargetSize' not in old
NEW = ('        camouflage = 100; // 29 Nov Aux Updater candidate (was 10.4): aircraft spotting value, as tested in build 5\r\n'
       '        visualTargetSize = 1; // 29 Nov candidate: full visual-sensor range (build 5 value)\r\n')
new = old.replace(A, NEW)
CHK = OUT / 'chk'; CHK.mkdir(exist_ok=True)  # config + its include files, for CfgConvert only
BS = chr(92)
for x in ents:
    nm = x[0].decode('latin-1').replace(BS, '/')
    if nm.lower().endswith(('sensors_arc170.hpp', 'panels.hpp')): print('include in PBO:', nm)
    if nm.lower().startswith('gozanti_wip/') and nm.lower().endswith(('.hpp', '.h', '.inc')) and nm.count('/') == 1:
        (CHK / nm.split('/')[1]).write_bytes(x[2])
src = CHK / 'config.cpp'; src.write_bytes(new.encode('latin-1'))
print('includes staged:', sorted(q.name for q in CHK.iterdir()))
d = subprocess.run([sys.executable, r'D:/AuxUpdater/tools/dupscope.py', str(src)], capture_output=True, text=True); print('dupscope:', d.stdout.strip()[-300:], d.returncode)
assert d.returncode == 0
c = subprocess.run([CFGC, '-bin', '-dst', str(OUT / 'cfgtest.bin'), str(src)], capture_output=True, text=True)
assert c.returncode == 0 and (OUT / 'cfgtest.bin').stat().st_size > 0, c.stdout + c.stderr
(OUT / 'cfgtest.bin').unlink()
r.main(LIVE, OUT / '41st_Vehicles.pbo', ['Gozanti_WIP\config.cpp=' + str(src)])
res = {'pbo': str(OUT / '41st_Vehicles.pbo'), 'sha256': hashlib.sha256((OUT / '41st_Vehicles.pbo').read_bytes()).hexdigest(),
       'live_sha256': hashlib.sha256(LIVE.read_bytes()).hexdigest(), 'changed': ['Gozanti_WIP\config.cpp']}
(OUT / 'build.json').write_text(json.dumps(res, indent=2)); print(json.dumps(res))
