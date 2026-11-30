r"""Build 6 pre-check (29 Nov): does the live P26z27 PBO content == the repo at a088d7e2 (the last commit before the 3 new pushes)
for every file the pushes touch, and for the rest of Gozanti_WIP? EOL-normalised text compare; binary sha compare."""
import hashlib, subprocess, sys
from pathlib import Path
sys.path.insert(0, r'D:/AuxUpdater/gulfix'); import replace_entries as r
BS = chr(92)
R = r'C:/Users/Miran/OneDrive/Documents/GitHub/41st-Kaid-Company-Aux-Mod/41st-Kaid-Company-Aux-Mod'
LIVE = Path(r'C:/Users/Miran/Downloads/Steam-aux-release-20261128-P26z27-radiation-gozanti/@41st_Kaid_Aux_Release/Addons')
def git(*a): return subprocess.run(['git', '-C', R, *a], capture_output=True).stdout
def lf(b): return b.replace(b'\r\n', b'\n').rstrip()
def key(n): return n.decode('latin-1').lower().replace(BS, '/')
for pbo, folder in (('41st_Vehicles', 'Gozanti_WIP'), ('41st_Armor', None)):
    props, ents, hv = r.parse((LIVE / (pbo + '.pbo')).read_bytes())
    idx = {key(e[0]): e for e in ents}
    print('==', pbo, 'prefix', dict(props).get(b'prefix'), 'entries', len(ents))
    if folder:
        files = git('ls-tree', '-r', '--name-only', 'a088d7e2', 'PUBLISHED MODPACK/%s/%s' % (pbo, folder)).decode().splitlines()
    else:
        files = ['PUBLISHED MODPACK/41st_Armor/config.cpp', 'PUBLISHED MODPACK/41st_Armor/Data/Uniforms/FST_P2_BodyLower_Hex_Dirty.paa']
    for f in files:
        rel = f[len('PUBLISHED MODPACK/%s/' % pbo):].lower()
        e = idx.get(rel)
        blob = git('show', 'a088d7e2:' + f)
        if blob.startswith(b'version https://git-lfs'):
            oid = [l for l in blob.decode().splitlines() if l.startswith('oid')][0][11:]
            print('  %-50s %s' % (rel, 'MISSING in PBO' if not e else ('SAME (lfs)' if hashlib.sha256(e[2]).hexdigest() == oid else 'DIFF (lfs)')))
        else:
            print('  %-50s %s' % (rel, 'MISSING in PBO' if not e else ('SAME' if lf(e[2]) == lf(blob) else 'DIFF')))
    if not folder:
        print('  data/helmets entries:', len([k for k in idx if k.startswith('data/helmets/')]), ' config entries:', [k for k in idx if k.endswith(('config.cpp', 'config.bin'))])
