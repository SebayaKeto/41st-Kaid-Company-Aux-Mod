r"""P26z29 (29 Nov 2026, Miran: "We need something live for Sun-2 in a few hours"; contents "Gozanti + radiation", "And the raider fix too", "and saber")
= live P26z28 (ManifestID 6711353927651314445)
  + CHG Addons/41st_Vehicles.pbo e048f11d: Gozanti camouflage 10.4 -> 100 + visualTargetSize 1
  + CHG Addons/BUZZ_Radiation.pbo c2aa4107: respawn points = decon zones (75 m setting); ACE full heal / Bacta keeps radiation (setting)
  + CHG Addons/FST_Saber_Handling.pbo b3c03626: Saber maxFordingDepth=2; Raider suspension 15 cm travel, spring 1.65e6 / damper 1.05e5 (80.8 t)
Unchanged files: hard links to the live P26z28 folder. Changed PBOs: copies of the sha-checked D: builds.
Never rewrite these files in place. Publish ONLY on Miran's own typed go naming P26z29. usage: make_p26z29.py OUT_NAME"""
import hashlib, json, os, shutil, sys
from pathlib import Path
DL = Path(r'C:/Users/Miran/Downloads')
BASE = DL / 'Steam-aux-release-20261129-P26z28-vwing-gozanti-armor'
OUT = DL / sys.argv[1]
B = {'Addons/FST_Saber_Handling.pbo': json.loads(Path(r'D:/AuxUpdater/saber_water/build_z29/build.json').read_text()),
     'Addons/41st_Vehicles.pbo': json.loads(Path(r'D:/AuxUpdater/gozcand/build/build.json').read_text()),
     'Addons/BUZZ_Radiation.pbo': json.loads(Path(r'D:/AuxUpdater/radfix/build/build.json').read_text())}
CHG = {
 'Addons/FST_Saber_Handling.pbo': 'P26z29: FST_Saber maxFordingDepth=2; Raider (FST_Vehicle_Land_SabreAPC) wheels L2-L7/R2-R7 maxDroop/maxCompression 0.15, spring 1650000, damper 105000',
 'Addons/41st_Vehicles.pbo': 'P26z29: Gozanti_WIP config camouflage 100 (was 10.4) + visualTargetSize 1; other 455 entries byte-identical',
 'Addons/BUZZ_Radiation.pbo': 'P26z29: preInit 2 settings (fullHealClears off, respawnDeconRadius 75), postInit full-heal gate, getExposure respawn decon; other 47 entries byte-identical',
}
def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for c in iter(lambda: f.read(8 << 20), b''): h.update(c)
    return h.hexdigest()
live = json.loads((BASE / 'publish-result.json').read_text(encoding='utf-8'))
assert live['status'] == 'Published and verified' and live['content_manifest_id'] == '6711353927651314445', live.get('content_manifest_id')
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
man['prepared_at'] = '2026-11-29 Aux Updater (live P26z28 + Gozanti spotting + radiation respawn/Bacta + Saber fording + Raider suspension); hard links'
man['publication_status'] = 'staged variant of %s; NOT published' % BASE.name
(OUT / 'RELEASE_MANIFEST.json').write_text(json.dumps(man, indent=2), encoding='utf-8')
shutil.copyfile(BASE / 'publish_release.py', OUT / 'publish_release.py')
(OUT / 'workshop-change-note.txt').write_text('''Gozanti spotting, radiation fixes, Saber and Raider

- Fixed: AI should now spot the Gozanti like any other aircraft.
- Fixed: respawn points act as decontamination zones, so you no longer respawn into radiation and die again.
- Changed: Bacta Tanks (and other full heals) no longer clear radiation. Use iodine, the Flush IV or decontamination.
- Fixed: Saber tanks can ford water up to 2 m deep, as in 3AS (was 0.5 m).
- Changed: the Raider has working suspension (it was bottomed out), for rough ground and banks.

Let Steam finish the update before joining. Update the server and headless clients, then start a new mission.
''', encoding='utf-8')
print(json.dumps({'out': str(OUT), 'files': man['file_count'], 'bytes': man['total_bytes'], 'changed': man['changed'],
                  'delta_bytes': man['total_bytes'] - live['file_size_bytes']}))
