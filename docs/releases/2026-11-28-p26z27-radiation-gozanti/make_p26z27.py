r"""P26z27 (28 Nov 2026, Miran: "No we need everything ASAP") = live P26z26 (ManifestID 8502866253138205417)
  + CHG Addons/BUZZ_Radiation.pbo: Bees' radiation commits c4c70526 + 4dc9efe5 + a1481741, Bacta rule merged (p26z27/make_p27parts.py)
  + CHG Addons/41st_Vehicles.pbo: Bees' 47c3b9f5 "[WIP] Gozanti" (new Gozanti_WIP folder)
  + CHG Addons/41st_Medical.pbo: Bacta rule v2, awake only (Miran 28 Nov "Bacta shouldnt work if youre uncon/downed"; p26z27/make_bacta27.py)
Nothing else. Real copies of every file, each sha-checked. Publish ONLY on Miran's own typed go naming P26z27. usage: make_p26z27.py OUT_NAME"""
import hashlib, json, shutil, sys
from pathlib import Path
DL = Path(r'C:/Users/Miran/Downloads')
BASE = DL / 'Steam-aux-release-20261127-P26z26-thirra13'
OUT = DL / sys.argv[1]
b = json.loads(Path(r'D:/AuxUpdater/p26z27/out/p27parts_build.json').read_text(encoding='utf-8'))['pbos']
CHG = {'Addons/BUZZ_Radiation.pbo': (Path(r'D:/AuxUpdater/p26z27/out/BUZZ_Radiation.pbo'), b['BUZZ_Radiation']['new_sha256'], b['BUZZ_Radiation']['new_bytes'],
       "Bees radiation c4c70526+4dc9efe5+a1481741 (rework, Bacta/PAK dose limit, death-loop fix); compat_fstmedical Bacta = rule v2 (awake only) AND dose limit",
       b['BUZZ_Radiation']['live_sha256']),
       'Addons/41st_Vehicles.pbo': (Path(r'D:/AuxUpdater/p26z27/out/41st_Vehicles.pbo'), b['41st_Vehicles']['new_sha256'], b['41st_Vehicles']['new_bytes'],
       'Bees 47c3b9f5 [WIP] Gozanti (Gozanti_WIP, 10 files added); every other entry byte-identical to live', b['41st_Vehicles']['live_sha256'])}
# 28 Nov, Miran typed "Bacta shouldnt work if youre uncon/downed": Bacta rule v2 (awake only) in 41st_Medical too (p26z27/make_bacta27.py)
m = json.loads(Path(r'D:/AuxUpdater/p26z27/out_bacta27/bacta27_build.json').read_text(encoding='utf-8'))['41st_Medical']
CHG['Addons/41st_Medical.pbo'] = (Path(r'D:/AuxUpdater/p26z27/out_bacta27/41st_Medical.pbo'), m['pbo_sha256'], m['pbo_bytes'],
       'Bacta rule v2 28 Nov (Miran: "Bacta shouldnt work if youre uncon/downed"): living, AWAKE patient, bleeding stopped, medic still; anywhere; '
       'config.cpp only (p26z27/make_bacta27.py)', m['src_sha256'])
def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for c in iter(lambda: f.read(8 << 20), b''): h.update(c)
    return h.hexdigest()
live = json.loads((BASE / 'publish-result.json').read_text(encoding='utf-8'))
assert live['status'] == 'Published and verified' and live['content_manifest_id'] == '8502866253138205417', live.get('content_manifest_id')
man = json.loads((BASE / 'RELEASE_MANIFEST.json').read_text(encoding='utf-8'))
assert man['file_count'] == live['file_count'] == 120 and man['total_bytes'] == live['file_size_bytes']
names = {e['file'].lower(): e for e in man['files']}
for k, v in CHG.items(): assert names[k.lower()]['sha256'] == v[4], k
for k, v in CHG.items(): assert sha(v[0]) == v[1] and v[0].stat().st_size == v[2], k
assert not OUT.exists(), OUT
A = OUT / '@41st_Kaid_Aux_Release'
for i, e in enumerate(man['files'], 1):
    dst = A / e['file']; dst.parent.mkdir(parents=True, exist_ok=True)
    if e['file'] in CHG:
        src, h, size, origin, _ = CHG[e['file']]
        shutil.copyfile(src, dst); assert sha(dst) == h and dst.stat().st_size == size, e['file']
        e.update({'bytes': size, 'sha256': h, 'origin': origin}); continue
    src = BASE / '@41st_Kaid_Aux_Release' / e['file']
    shutil.copyfile(src, dst)   # real copy, new file id
    assert dst.stat().st_size == e['bytes'] and sha(dst) == e['sha256'], e['file']
    if i % 20 == 0: print(i, 'files', flush=True)
man['base_release'] = BASE.name; man['base_time_updated'] = live['time_updated']; man['base_file_size'] = live['file_size_bytes']
man['base_content_manifest_id'] = live['content_manifest_id']
man['added'] = []; man['changed'] = sorted(CHG); man['removed'] = []
man['file_count'] = len(man['files']); man['total_bytes'] = sum(e['bytes'] for e in man['files'])
man['prepared_at'] = '2026-11-28 Aux Updater (live P26z26 + Bacta v2 awake-only + Bees radiation, Bacta merged + Gozanti WIP); real copies'
man['publication_status'] = 'staged variant of %s; NOT published' % BASE.name
(OUT / 'RELEASE_MANIFEST.json').write_text(json.dumps(man, indent=2), encoding='utf-8')
shutil.copyfile(BASE / 'publish_release.py', OUT / 'publish_release.py')
(OUT / 'workshop-change-note.txt').write_text('''Radiation fixes + Gozanti (test)

- Fixed: radiation no longer causes an endless death loop; your dose clears when you die.
- Updated: radiation system reworked and cleaned up.
- Updated: Bacta Tank and Personal Aid Kit won't work on a patient with a high radiation dose.
- Changed: Bacta no longer works on downed (unconscious) patients. The patient must be awake with all bleeding bandaged.
- Added: Gozanti heavy-lift ship (work in progress, for testing).

Let Steam finish the update before joining. Update the server and headless clients, then start a new mission.
''', encoding='utf-8')
print(json.dumps({'out': str(OUT), 'files': man['file_count'], 'bytes': man['total_bytes'], 'changed': man['changed'],
                  'delta_bytes': man['total_bytes'] - live['file_size_bytes']}))
