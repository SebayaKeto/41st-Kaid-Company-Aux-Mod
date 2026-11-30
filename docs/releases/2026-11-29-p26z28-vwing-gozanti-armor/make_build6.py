r"""BUILD 6 (29 Nov 2026, Miran "Yes, build 6") onto the LIVE P26z27 PBOs (ManifestID 8442822988496544807). Staged only;
publish only on Miran's typed go naming the release.
- 41st_Vehicles.pbo: build 3/5 V-Wing adds (Vwing/config.cpp + 3 green textures), and Bees' "Gozanti Update" (origin/main ac849bb0):
  Gozanti_WIP/config.cpp + functions/fnc_gozInit.sqf replaced, functions/fnc_gozLights.sqf added. The Aux Updater build 5 Gozanti
  signature/cost patch is DROPPED: Bees' commit sets its own camouflage/radar/ir/threat/cost/armour.
- 41st_Armor.pbo: CT-2225House 17c4d676 + 9845eaa1: config.cpp replaced (Clanker/Hades/Shadow P2 helmets, Terra armour),
  5 new textures added, FST_P2_BodyLower_Hex_Dirty.paa replaced (LFS objects fetched, sha == oid).
- FST_ShipScripts.pbo: build 5's PBO unchanged (V-Wing spawner entry), sha-checked.
Pre-check: drift_check.py showed live == repo a088d7e2 for every touched file. Checks here: each replaced entry == a088d7e2 before the
swap (EOL-normalised); read-back: untouched entries byte-identical, props/headers kept; dupscope 0 + CfgConvert -bin on every config.cpp
of both PBOs (unpacked to temp); every 41st_Armor\ / 41st_Vehicles\Vwing|Gozanti_WIP path in the changed text exists in the PBO.
usage: make_build6.py OUTDIR"""
import hashlib, json, re, shutil, subprocess, sys, tempfile
from pathlib import Path
sys.path.insert(0, r'D:/AuxUpdater/gulfix'); import replace_entries as r
BS = chr(92)
REPO = r'C:/Users/Miran/OneDrive/Documents/GitHub/41st-Kaid-Company-Aux-Mod/41st-Kaid-Company-Aux-Mod'
LIVE = Path(r'C:/Users/Miran/Downloads/Steam-aux-release-20261128-P26z27-radiation-gozanti/@41st_Kaid_Aux_Release/Addons')
B5 = Path(r'D:/AuxUpdater/vwing41/build5')
SRC = Path(r'D:/AuxUpdater/vwing41/src/Vwing')
TEX = Path(r'D:/AuxUpdater/vwing41/out')
LFS = Path(r'D:/AuxUpdater/build6/src_push29')
CFGC = r'C:/Program Files (x86)/Steam/steamapps/common/Arma 3 Tools/CfgConvert/CfgConvert.exe'
BASE, NEW = 'a088d7e2', 'origin/main'
OUT = Path(sys.argv[1]); assert not OUT.exists(), OUT; OUT.mkdir(parents=True)


def git(*a):
    p = subprocess.run(['git', '-C', REPO, *a], capture_output=True); assert p.returncode == 0, (a, p.stderr[-300:]); return p.stdout
def lf(b): return b.replace(b'\r\n', b'\n')
def sha(b): return hashlib.sha256(b).hexdigest()
def key(n): return n.decode('latin-1').lower().replace(BS, '/')
def bal(b):
    t = re.sub(rb'"[^"]*"', b'""', re.sub(rb'//[^\n]*', b'', re.sub(rb'/\*.*?\*/', b'', b, flags=re.S)))
    return all(t.count(o) == t.count(c) for o, c in ((b'(', b')'), (b'[', b']'), (b'{', b'}')))
def text_like(old, new):  # keep the live entry's EOL style
    n = lf(new); return n.replace(b'\n', b'\r\n') if b'\r\n' in old else n


def rebuild(pbo, replace, adds, binary_replace=()):
    """replace: {rel_lower: (repo_path, new_text_bytes)}; adds: [(pbo_path_with_backslashes, bytes)]; binary_replace: {rel_lower: bytes}"""
    data = (LIVE / (pbo + '.pbo')).read_bytes()
    props, ents, hv = r.parse(data); _, old, _ = r.parse(data)
    idx = {key(e[0]): k for k, e in enumerate(ents)}
    changed = {}
    for rel, (rp, newb) in replace.items():
        e = ents[idx[rel]]; assert e[1][0] == 0, rel
        assert lf(e[2]).rstrip() == lf(git('show', BASE + ':' + rp)).rstrip(), ('live != repo base', rel)
        nb = text_like(e[2], newb); assert bal(nb), rel
        changed[rel] = {'live_sha256': sha(e[2]), 'new_sha256': sha(nb)}
        e[2] = nb; e[1][1] = e[1][4] = len(nb)
    for rel, nb in dict(binary_replace).items():
        e = ents[idx[rel]]; assert e[1][0] == 0, rel
        changed[rel] = {'live_sha256': sha(e[2]), 'new_sha256': sha(nb)}
        e[2] = nb; e[1][1] = e[1][4] = len(nb)
    for p, b in adds:
        assert key(p.encode('latin-1')) not in idx, ('already in PBO', p)
        ents.append([p.encode('latin-1'), [0, len(b), 0, 0, len(b)], b])
    built = r.build(props, ents, hv); (OUT / (pbo + '.pbo')).write_bytes(built)
    np_, ne, nh = r.parse(built)
    assert np_ == props and nh == hv and len(ne) == len(old) + len(adds)
    same = 0
    for (on, oh, op), (nn, nhd, npl) in zip(old, ne):
        assert on == nn
        if key(on) in changed: assert sha(npl) == changed[key(on)]['new_sha256']; continue
        assert oh == nhd and op == npl; same += 1
    for (p, b), (nn, nhd, npl) in zip(adds, ne[len(old):]):
        assert nn == p.encode('latin-1') and npl == b
    names = {key(n) for n, _, _ in ne}
    cfgs = sorted(n.decode('latin-1').replace(BS, '/') for n, _, _ in ne if key(n).split('/')[-1] == 'config.cpp')
    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        for n, h, p in ne:  # text files only (configs + their includes); 41st_Armor has a name that clashes with a folder
            if key(n).rsplit('.', 1)[-1] not in ('cpp', 'hpp', 'h', 'inc', 'sqf', 'ext', 'txt'): continue
            f = root / n.decode('latin-1').replace(BS, '/'); f.parent.mkdir(parents=True, exist_ok=True); f.write_bytes(p)
        bad = []
        for c in cfgs:
            d = subprocess.run([sys.executable, r'D:/AuxUpdater/tools/dupscope.py', str(root / c)], capture_output=True, text=True)
            cv = subprocess.run([CFGC, '-bin', '-dst', str(root / (c + '.bin')), str(root / c)], capture_output=True, text=True, cwd=str((root / c).parent))
            if d.returncode != 0 or cv.returncode != 0:
                bad.append((c, d.returncode, d.stdout[-300:], cv.returncode, cv.stdout[-300:], cv.stderr[-300:]))
        assert not bad, bad
    return {'live_sha256': sha(data), 'new_sha256': sha(built), 'new_bytes': len(built), 'entries': len(ne), 'identical': same,
            'changed': changed, 'added': {p: sha(b) for p, b in adds}, 'configs_checked': len(cfgs)}, names


def paths_exist(texts, prefix, names, scope, base_texts=()):
    """every quoted '<prefix>\\...' file path in texts whose folder is in scope must exist in the PBO. A path that the LIVE text
    (base_texts) already referenced is a pre-existing miss: returned for the report, not failed."""
    E = (BS * 2).encode()  # a literal backslash in a regex
    def refs(ts):
        out = set()
        for t in ts:
            for m in re.finditer(rb'"' + E + rb'?(' + prefix.encode() + rb'(?:' + E + rb')+[^"]+\.(?:paa|p3d|rvmat|sqf|hpp|ogg|wss))"', t, re.I):
                out.add(re.sub(r'\\+', '/', m.group(1).decode()).lower())
        return out
    base = refs(base_texts)
    miss = sorted(p for p in refs(texts) if any(p[len(prefix) + 1:].startswith(s) for s in scope) and p[len(prefix) + 1:] not in names)
    new_miss = [p for p in miss if p not in base]
    assert not new_miss, ('paths missing in PBO (new in this change)', new_miss)
    return [p for p in miss if p in base]


rep = {'base': 'P26z27 8442822988496544807', 'repo_base': BASE, 'repo_new': git('rev-parse', NEW).decode().strip(), 'pbos': {}}

# ---- FST_ShipScripts: build 5 PBO as is
shutil.copy2(B5 / 'FST_ShipScripts.pbo', OUT / 'FST_ShipScripts.pbo')
assert sha((OUT / 'FST_ShipScripts.pbo').read_bytes()).startswith('dbc69e69933d82a0')
rep['pbos']['FST_ShipScripts'] = {'new_sha256': sha((OUT / 'FST_ShipScripts.pbo').read_bytes()), 'note': 'build 5 PBO unchanged'}

# ---- 41st_Vehicles
G = 'PUBLISHED MODPACK/41st_Vehicles/Gozanti_WIP/'
gcfg = git('show', NEW + ':' + G + 'config.cpp'); ginit = git('show', NEW + ':' + G + 'functions/fnc_gozInit.sqf')
glights = git('show', NEW + ':' + G + 'functions/fnc_gozLights.sqf')
assert b'cost = 100000000;' in gcfg and b'threat[] = {0.9, 1, 1};' in gcfg and b'BUZZ_fnc_gozLights' in ginit
vdata = (LIVE / '41st_Vehicles.pbo').read_bytes(); _, ve, _ = r.parse(vdata)
crlf_v = b'\r\n' in next(e for e in ve if key(e[0]).endswith('config.cpp'))[2]
gl_crlf = b'\r\n' in next(e for e in ve if key(e[0]) == 'gozanti_wip/functions/fnc_gozinit.sqf')[2]
vcfg = lf((SRC / 'config.cpp').read_bytes()); vcfg = vcfg.replace(b'\n', b'\r\n') if crlf_v else vcfg
glights = lf(glights).replace(b'\n', b'\r\n') if gl_crlf else lf(glights)
assert bal(vcfg) and bal(glights)
vadds = [('Vwing' + BS + 'config.cpp', vcfg)] + [('Vwing' + BS + 'Data' + BS + '%s.paa' % n, (TEX / ('%s.paa' % n)).read_bytes())
                                              for n in ('FST_Vwing_Main_co', 'FST_Vwing_Wings_co', 'FST_Vwing_AstromechDroid_co')]
gdir = next(e[0].decode('latin-1') for e in ve if key(e[0]) == 'gozanti_wip/functions/fnc_gozinit.sqf').rsplit(BS, 1)[0]
vadds.append((gdir + BS + 'fnc_gozLights.sqf', glights))
rep['pbos']['41st_Vehicles'], vnames = rebuild('41st_Vehicles', {
    'gozanti_wip/config.cpp': (G + 'config.cpp', gcfg),
    'gozanti_wip/functions/fnc_gozinit.sqf': (G + 'functions/fnc_gozInit.sqf', ginit)}, vadds)
paths_exist([vcfg, gcfg], '41st_Vehicles', vnames, ('vwing/', 'gozanti_wip/'))

# ---- 41st_Armor
A = 'PUBLISHED MODPACK/41st_Armor/'
acfg = git('show', NEW + ':' + A + 'config.cpp')
adata = (LIVE / '41st_Armor.pbo').read_bytes(); _, ae, _ = r.parse(adata)
def adir(sub):  # existing casing of the Data\Helmets / Data\Uniforms folders; the PBO mixes '/' and '\' names, use a '\' one
    n = next(e[0].decode('latin-1') for e in ae if key(e[0]).rsplit('/', 1)[0] == sub and BS in e[0].decode('latin-1'))
    d = n.rsplit(BS, 1)[0]; assert d.lower().replace(BS, '/') == sub, (sub, n); return d
hd, ud = adir('data/helmets'), adir('data/uniforms')
aadds = [(hd + BS + n, (LFS / n).read_bytes()) for n in ('FST_P2_Helmet_Clanker.paa', 'FST_P2_Helmet_Hades.paa', 'FST_P2_Helmet_Shadow.paa')]
aadds += [(ud + BS + n, (LFS / n).read_bytes()) for n in ('FST_P2_BodyLower_Terra.paa', 'FST_P2_BodyUpper_Terra.paa')]
for p, b in aadds:
    oid = [l for l in git('show', NEW + ':' + A + 'Data/' + ('Helmets/' if 'Helmet_' in p else 'Uniforms/') + p.rsplit(BS, 1)[1]).decode().splitlines() if l.startswith('oid')][0][11:]
    assert sha(b) == oid, p
hex_new = (LFS / 'FST_P2_BodyLower_Hex_Dirty.paa').read_bytes()
assert sha(hex_new) == [l for l in git('show', NEW + ':' + A + 'Data/Uniforms/FST_P2_BodyLower_Hex_Dirty.paa').decode().splitlines() if l.startswith('oid')][0][11:]
rep['pbos']['41st_Armor'], anames = rebuild('41st_Armor', {'config.cpp': (A + 'config.cpp', acfg)}, aadds,
                                           {'data/uniforms/fst_p2_bodylower_hex_dirty.paa': hex_new})
live_acfg = next(e[2] for e in ae if key(e[0]) == 'config.cpp')
rep['pbos']['41st_Armor']['preexisting_missing_paths'] = paths_exist([acfg], '41st_Armor', anames, ('data/',), [live_acfg])
for p, b in aadds: assert key(p.encode('latin-1')) in anames and key(p.encode('latin-1')).count('/') == 2, p

(OUT / 'build6.json').write_text(json.dumps(rep, indent=2), encoding='utf-8')
for k, v in rep['pbos'].items():
    print(k, v['new_sha256'][:16], v.get('new_bytes', ''), '%s/%s identical' % (v.get('identical', '-'), v.get('entries', '-')),
          'configs', v.get('configs_checked', '-'), 'changed', list(v.get('changed', {})), 'added', len(v.get('added', {})))
