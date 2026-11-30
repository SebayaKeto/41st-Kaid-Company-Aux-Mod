r"""P26z30 FST_Saber_Handling (29 Nov 2026, Miran: Raider "lost turning and movement control in the water on Suddra and just skidded").
= live P26z29 FST_Saber_Handling b3c03626 + ONE water change in class FST_Vehicle_Land_SabreAPC, picked from the v10 turn test:
  nofloat: canFloat=0 (drives on the bed, tracks keep grip; maxFordingDepth 8 keeps the engine on)
  damp   : waterLinearDampingCoefX=10; waterLinearDampingCoefY=10; waterAngularDampingCoef=5 (Saber values)
usage: make_handling30.py nofloat|damp"""
import sys, subprocess, hashlib, json
from pathlib import Path
sys.path.insert(0, r'D:/AuxUpdater/gulfix'); import replace_entries as r
V = sys.argv[1]; LINE = {'nofloat': 'canFloat=0;', 'damp': 'waterLinearDampingCoefX=10; waterLinearDampingCoefY=10; waterAngularDampingCoef=5;'}[V]
LIVE = Path(r'C:/Users/Miran/Downloads/Steam-aux-release-20261129-P26z29-gozanti-radiation-saber-raider/@41st_Kaid_Aux_Release/Addons/FST_Saber_Handling.pbo')
CFGC = r'C:/Program Files (x86)/Steam/steamapps/common/Arma 3 Tools/CfgConvert/CfgConvert.exe'
OUT = Path(r'D:/AuxUpdater/p26z30/build_' + V); OUT.mkdir(exist_ok=True)
d = LIVE.read_bytes(); assert hashlib.sha256(d).hexdigest().startswith('b3c03626')
props, ents, hv = r.parse(d); old = ents[0][2].decode('latin-1')
a = ' class FST_Vehicle_Land_SabreAPC: FST_Vehicle_Land_SabreAPC_base_F {\r\n'
assert old.count(a) == 1
new = old.replace(a, a + '  ' + LINE + ' // 29 Nov P26z30: in-water control (Miran: "lost turning and movement control in the water ... just skidded"), v10 turn test pick: ' + V + '\r\n')
new = new.replace('// 29 Nov: Saber maxFordingDepth=2', '// 29 Nov P26z30: Raider water ' + V + '.\r\n// 29 Nov: Saber maxFordingDepth=2', 1)
src = OUT / 'config.cpp'; src.write_bytes(new.encode('latin-1'))
dd = subprocess.run([sys.executable, r'D:/AuxUpdater/tools/dupscope.py', str(src)], capture_output=True, text=True); assert dd.returncode == 0, dd.stdout
c = subprocess.run([CFGC, '-bin', '-dst', str(OUT / 'chk.bin'), str(src)], capture_output=True, text=True); assert c.returncode == 0, c.stdout + c.stderr
(OUT / 'chk.bin').unlink()
r.main(LIVE, OUT / 'FST_Saber_Handling.pbo', ['config.cpp=' + str(src)])
res = {'pbo': str(OUT / 'FST_Saber_Handling.pbo'), 'sha256': hashlib.sha256((OUT / 'FST_Saber_Handling.pbo').read_bytes()).hexdigest(), 'live_sha256': hashlib.sha256(d).hexdigest(), 'variant': V}
(OUT / 'build.json').write_text(json.dumps(res, indent=2)); print(json.dumps(res))
