r"""P26z27 parts (28 Nov 2026, Miran: "No we need everything ASAP"): everything on GitHub main that is not live, applied to the LIVE P26z26 PBOs.
- BUZZ_Radiation.pbo: Bees c4c70526 + 4dc9efe5 + a1481741 (radiation rework, Bacta/PAK dose limit, death-loop fix) on top of the live 6764d96a.
  compat_fstmedical/config.cpp is MERGED: Bees' file put back the OLD Bacta rule (isInStableCondition); here the Bacta condition = the
  P26z25 rule (alive, all bleeding stopped, medic still; conscious or unconscious) AND Bees' dose limit.
- 41st_Vehicles.pbo: Bees 47c3b9f5 "[WIP] Gozanti" (new Gozanti_WIP folder, 10 files). Saber/config.cpp keeps the LIVE P26z13 fix (repo lacks it).
Each changed entry: live bytes == the BASE file (EOL-normalised) asserted first; written in the live entry's line-ending style.
Checks: every config.cpp in the PBO dupscope 0 + CfgConvert -bin rc 0 (unpacked to a temp dir so #includes resolve); bracket balance on
changed/added sqf/hpp/cpp; every CfgFunctions file path exists; read-back: untouched entries byte-identical. usage: make_p27parts.py OUTDIR"""
import hashlib, json, re, subprocess, sys, tempfile
from pathlib import Path
sys.path.insert(0, r'D:/AuxUpdater/gulfix'); import replace_entries as r
BS = chr(92)
LIVE = Path(r'C:/Users/Miran/Downloads/Steam-aux-release-20261127-P26z26-thirra13/@41st_Kaid_Aux_Release/Addons')
REPO = r'C:/Users/Miran/OneDrive/Documents/GitHub/41st-Kaid-Company-Aux-Mod/41st-Kaid-Company-Aux-Mod'
CFGC = r'C:/Program Files (x86)/Steam/steamapps/common/Arma 3 Tools/CfgConvert/CfgConvert.exe'
TARGET = '47c3b9f5'
OUT = Path(sys.argv[1]); assert not OUT.exists(), OUT; OUT.mkdir(parents=True)


def git(*a):
    p = subprocess.run(['git', '-C', REPO, *a], capture_output=True)
    assert p.returncode == 0, (a, p.stderr)
    return p.stdout


def show(rev, path): return git('show', '%s:%s' % (rev, path))
def lf(b): return b.replace(b'\r\n', b'\n')
def sha(b): return hashlib.sha256(b).hexdigest()


def bal(b):
    t = re.sub(rb'"[^"]*"', b'""', re.sub(rb'//[^\n]*', b'', re.sub(rb'/\*.*?\*/', b'', b, flags=re.S)))
    return all(t.count(o) == t.count(c) for o, c in ((b'(', b')'), (b'[', b']'), (b'{', b'}')))


def names(base, folder, status):
    rows = git('diff', '--name-status', base, TARGET, '--', 'PUBLISHED MODPACK/' + folder).decode().splitlines()
    return [l.split('\t', 1)[1].split('/', 2)[2] for l in rows if l.split('\t')[0] == status]


OLD_BACTA = (b"condition = \"([_this select 1] call ace_medical_status_fnc_isInStableCondition) && {speed (_this select 0) < 1} && "
             b"{((_this select 1) getVariable ['BUZZ_Radiation_dose', 0]) < (missionNamespace getVariable ['BUZZ_Radiation_pakMaxDose', 25])}\";")
NEW_BACTA = (b"// Merged 28 Nov (Aux Updater): the 41st Bacta rule v2 (Miran 28 Nov \"Bacta shouldnt work if youre uncon/downed\": living, AWAKE patient,\n"
             b"        // all bleeding stopped, medic still, no vitals check) AND Bees' radiation dose limit. Bees' original line put back the old isInStableCondition rule.\n"
             b"        condition = \"alive _patient && {!(_patient getVariable ['ACE_isUnconscious', false])} && {(_patient getVariable ['ace_medical_woundBleeding', 0]) == 0} && {speed _medic < 1} && "
             b"{(_patient getVariable ['BUZZ_Radiation_dose', 0]) < (missionNamespace getVariable ['BUZZ_Radiation_pakMaxDose', 25])}\";")


def fix_bacta(b):
    assert lf(b).count(OLD_BACTA) == 1, 'Bees Bacta line not found exactly once'
    return lf(b).replace(OLD_BACTA, NEW_BACTA)


BR = 'BUZZ_Radiation'
PLAN = {
    'BUZZ_Radiation': {'base': '6764d96ac40977a3cda76bef981e75fc64eac5dd', 'change': names('6764d96a', BR, 'M'), 'add': names('6764d96a', BR, 'A'),
                       'transform': {'compat_fstmedical/config.cpp': fix_bacta}},
    '41st_Vehicles': {'base': '47c3b9f5~1', 'change': [], 'add': names('47c3b9f5~1', '41st_Vehicles', 'A'), 'transform': {}},
}
assert not names('6764d96a', BR, 'D') and not names('47c3b9f5~1', '41st_Vehicles', 'M') and not names('47c3b9f5~1', '41st_Vehicles', 'D')
rep = {'target': TARGET, 'pbos': {}}
for pbo, plan in PLAN.items():
    data = (LIVE / (pbo + '.pbo')).read_bytes()
    props, ents, hv = r.parse(data)
    _, old, _ = r.parse(data)
    idx = {e[0].decode('latin-1').lower().replace(BS, '/'): i for i, e in enumerate(ents)}
    done = {}
    for rel in plan['change']:
        i = idx[rel.lower()]
        e = ents[i]
        assert e[1][0] == 0, (pbo, rel, 'compressed')
        path = 'PUBLISHED MODPACK/%s/%s' % (pbo, rel)
        before, after = show(plan['base'], path), show(TARGET, path)
        assert lf(e[2]).rstrip() == lf(before).rstrip(), ('live != base', pbo, rel)
        after = plan['transform'].get(rel, lambda x: x)(after)
        crlf = b'\r\n' in e[2]
        new = lf(after).replace(b'\n', b'\r\n') if crlf else lf(after)
        if rel.endswith(('.sqf', '.hpp', '.cpp')):
            assert bal(new), ('brackets', rel)
        e[2] = new
        e[1][1] = e[1][4] = len(new)
        done[rel] = {'live_sha256': sha(old[i][2]), 'new_sha256': sha(new), 'crlf': crlf}
    sib = next(e for e in ents if e[0].decode('latin-1').lower().replace(BS, '/').endswith(('.sqf', '.cpp')))
    crlf_style = b'\r\n' in sib[2]
    for rel in plan['add']:
        assert rel.lower() not in idx, rel
        b = lf(plan['transform'].get(rel, lambda x: x)(show(TARGET, 'PUBLISHED MODPACK/%s/%s' % (pbo, rel))))
        b = b.replace(b'\n', b'\r\n') if crlf_style else b
        if rel.endswith(('.sqf', '.hpp', '.cpp')):
            assert bal(b), ('brackets', rel)
        ents.append([rel.replace('/', BS).encode('latin-1'), [0, len(b), 0, 0, len(b)], b])
        done[rel] = {'added': True, 'new_sha256': sha(b)}
    built = r.build(props, ents, hv)
    dst = OUT / (pbo + '.pbo')
    dst.write_bytes(built)
    nprops, nents, nhv = r.parse(dst.read_bytes())
    assert nprops == props and nhv == hv and len(nents) == len(old) + len(plan['add'])
    chg = {x.lower() for x in plan['change']}
    same = 0
    for (on, oh, op), (nn, nh, np) in zip(old, nents):
        assert on == nn
        if on.decode('latin-1').lower().replace(BS, '/') in chg:
            continue
        assert oh == nh and op == np
        same += 1
    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        for n, h, p in nents:
            f = root / n.decode('latin-1').replace(BS, '/')
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_bytes(p)
        nm = {n.decode('latin-1').lower().replace(BS, '/'): n.decode('latin-1').replace(BS, '/') for n, _, _ in nents}
        cfgs = sorted(v for k, v in nm.items() if k.split('/')[-1] == 'config.cpp')
        for c in cfgs:
            d = subprocess.run([sys.executable, r'D:/AuxUpdater/tools/dupscope.py', str(root / c)], capture_output=True, text=True)
            assert d.returncode == 0, (c, d.stdout)
            cv = subprocess.run([CFGC, '-bin', '-dst', str(root / (c + '.bin')), str(root / c)], capture_output=True, text=True, cwd=str((root / c).parent))
            assert cv.returncode == 0 and (root / (c + '.bin')).stat().st_size > 0, (c, cv.stdout, cv.stderr)
        pre = (dict(props).get(b'prefix') or pbo.encode()).decode().lower().replace(BS, '/')
        missing = []
        for n, _, p in nents:
            if not n.decode('latin-1').lower().endswith(('.cpp', '.hpp')):
                continue
            for m in re.finditer(rb'file\s*=\s*"([^"]+)"', p):
                fp = m.group(1).decode('latin-1').lower().replace(BS, '/').lstrip('/')
                rel_fp = fp[len(pre) + 1:]
                # a CfgFunctions class-level file = may name a FOLDER (pre-existing in live: AT-RT, Saber); accept a folder prefix
                if fp.startswith(pre + '/') and rel_fp not in nm and not any(k.startswith(rel_fp + '/') for k in nm):
                    missing.append(fp)
        assert not missing, (pbo, missing)
    rep['pbos'][pbo] = {'live_sha256': sha(data), 'new_sha256': sha(built), 'new_bytes': len(built), 'entries': len(nents),
                        'identical': same, 'changed_or_added': done, 'configs_checked': cfgs, 'prefix': pre}
(OUT / 'p27parts_build.json').write_text(json.dumps(rep, indent=2), encoding='utf-8')
print(json.dumps({k: (v['new_sha256'][:12], v['new_bytes'], '%d/%d identical' % (v['identical'], v['entries']), len(v['changed_or_added']),
                      v['configs_checked'], v['prefix']) for k, v in rep['pbos'].items()}, indent=1))
