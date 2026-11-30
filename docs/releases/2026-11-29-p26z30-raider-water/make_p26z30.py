r"""P26z30 (29 Nov 2026, Miran: Raider "lost turning and movement control in the water on Suddra and just skidded")
= live P26z29 (ManifestID 6459319898976426805)
  + CHG Addons/FST_Saber_Handling.pbo 21876621: Raider canFloat=0 (v10 turn test: live/Saber-drag lock into a 41 deg/s spin in water whatever the
    order; no-float straightens and holds a line at 0.8 and 2.7 m, engine stays on with maxFordingDepth 8)
Unchanged files: hard links to the live P26z29 folder. Publish ONLY on Miran's own typed go naming P26z30. usage: make_p26z30.py OUT_NAME"""
import hashlib, json, os, shutil, sys
from pathlib import Path
DL = Path(r'C:/Users/Miran/Downloads')
BASE = DL / 'Steam-aux-release-20261129-P26z29-gozanti-radiation-saber-raider'
OUT = DL / sys.argv[1]
B = {'Addons/FST_Saber_Handling.pbo': json.loads(Path(r'D:/AuxUpdater/p26z30/build_nofloat/build.json').read_text())}
CHG = {
 'Addons/FST_Saber_Handling.pbo': 'P26z30: + Raider canFloat=0 (in-water steering); rest as P26z29',
}
def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for c in iter(lambda: f.read(8 << 20), b''): h.update(c)
    return h.hexdigest()
live = json.loads((BASE / 'publish-result.json').read_text(encoding='utf-8'))
assert live['status'] == 'Published and verified' and live['content_manifest_id'] == '6459319898976426805', live.get('content_manifest_id')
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
man['prepared_at'] = '2026-11-29 Aux Updater (live P26z29 + Raider in-water steering, canFloat=0); hard links'
man['publication_status'] = 'staged variant of %s; NOT published' % BASE.name
(OUT / 'RELEASE_MANIFEST.json').write_text(json.dumps(man, indent=2), encoding='utf-8')
shutil.copyfile(BASE / 'publish_release.py', OUT / 'publish_release.py')
(OUT / 'workshop-change-note.txt').write_text('''Raider water handling

- Fixed: the Raider no longer spins out and skids in water. It now drives along the bottom with full steering (fords up to 8 m; keep out of the deepest pools if turned out).

Let Steam finish the update before joining. Update the server and headless clients, then start a new mission.
''', encoding='utf-8')
print(json.dumps({'out': str(OUT), 'files': man['file_count'], 'bytes': man['total_bytes'], 'changed': man['changed'],
                  'delta_bytes': man['total_bytes'] - live['file_size_bytes']}))
