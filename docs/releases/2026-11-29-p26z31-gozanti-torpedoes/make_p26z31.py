r"""P26z31 (29 Nov 2026, Miran: "We need to push what we can, even if its untested within 10 mins") = live P26z30 (ManifestID 3206586124029658317)
  + CHG Addons/41st_Vehicles.pbo 9781b5a1: Gozanti_WIP config = Bees ec0992d7 (pylon replaced by a 2x Proton Torpedo rack; base classes in FST_LAAT,
    already required) + our camouflage 100 / visualTargetSize 1. Other 455 entries byte-identical. NOT engine-tested.
Publish ONLY on Miran's own typed go naming P26z31. usage: make_p26z31.py OUT_NAME"""
import hashlib, json, os, shutil, sys
from pathlib import Path
DL = Path(r'C:/Users/Miran/Downloads')
BASE = DL / 'Steam-aux-release-20261129-P26z30-raider-water'
OUT = DL / sys.argv[1]
B = {'Addons/41st_Vehicles.pbo': json.loads(Path(r'D:/AuxUpdater/p26z31/build/build.json').read_text())}
CHG = {
 'Addons/41st_Vehicles.pbo': 'P26z31: Gozanti = Bees ec0992d7 proton torpedo rack + our camouflage 100; rest byte-identical',
}
def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for c in iter(lambda: f.read(8 << 20), b''): h.update(c)
    return h.hexdigest()
live = json.loads((BASE / 'publish-result.json').read_text(encoding='utf-8'))
assert live['status'] == 'Published and verified' and live['content_manifest_id'] == '3206586124029658317', live.get('content_manifest_id')
man = json.loads((BASE / 'RELEASE_MANIFEST.json').read_text(encoding='utf-8'))
assert man['file_count'] == live['file_count'] == 120 and man['total_bytes'] == live['file_size_bytes']
names = {e['file'].lower(): e for e in man['files']}
for k, bj in B.items():
    assert names[k.lower()]['sha256'] == bj['live_sha256'], ('live sha != build base', k)
    assert sha(bj['pbo']) == bj['sha256'], k
assert shutil.disk_usage('C:/').free > 8e9
assert not OUT.exists(), OUT
A = OUT / '@41st_Kaid_Aux_Release'
for e in man['files']:
    dst = A / e['file']; dst.parent.mkdir(parents=True, exist_ok=True)
    if e['file'] in CHG:
        shutil.copyfile(B[e['file']]['pbo'], dst)
        e.update({'bytes': dst.stat().st_size, 'sha256': B[e['file']]['sha256'], 'origin': CHG[e['file']]}); continue
    src = BASE / '@41st_Kaid_Aux_Release' / e['file']; assert src.stat().st_size == e['bytes'], e['file']
    os.link(src, dst)
for k in CHG: assert sha(A / k) == names[k.lower()]['sha256'], k
man['base_release'] = BASE.name; man['base_time_updated'] = live['time_updated']; man['base_file_size'] = live['file_size_bytes']
man['base_content_manifest_id'] = live['content_manifest_id']
man['added'] = []; man['changed'] = sorted(CHG); man['removed'] = []
man['file_count'] = len(man['files']); man['total_bytes'] = sum(e['bytes'] for e in man['files'])
man['prepared_at'] = '2026-11-29 Aux Updater (live P26z30 + Bees Gozanti proton torpedoes); hard links; NOT engine-tested'
man['publication_status'] = 'staged variant of %s; NOT published' % BASE.name
(OUT / 'RELEASE_MANIFEST.json').write_text(json.dumps(man, indent=2), encoding='utf-8')
shutil.copyfile(BASE / 'publish_release.py', OUT / 'publish_release.py')
(OUT / 'workshop-change-note.txt').write_text('''Gozanti torpedoes

- Changed: the Gozanti's pylon is replaced by a rack of 2 Proton Torpedoes.

Let Steam finish the update before joining. Update the server and headless clients, then start a new mission.
''', encoding='utf-8')
print(json.dumps({'out': str(OUT), 'files': man['file_count'], 'bytes': man['total_bytes'], 'changed': man['changed'],
                  'delta_bytes': man['total_bytes'] - live['file_size_bytes']}))
