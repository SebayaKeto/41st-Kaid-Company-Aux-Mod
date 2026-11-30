r"""P26z28 (29 Nov 2026, Miran: "Can we push at least the gozanti if not everything?") = live P26z27 (ManifestID 8442822988496544807)
  + CHG Addons/41st_Vehicles.pbo 591a858a: V-Wing (escort interceptor, 41st green) + Bees ac849bb0 "Gozanti Update"
  + CHG Addons/41st_Armor.pbo fd30f8ab: CT-2225House 17c4d676 + 9845eaa1 (Clanker/Hades/Shadow P2 helmets, Terra armour, Hex Lower Dirty)
  + CHG Addons/FST_ShipScripts.pbo dbc69e69: V-Wing in the pilot vehicle spawner
= build 6 (D:/AuxUpdater/build6/BUILD_NOTE.md). NOT ENGINE-TESTED (Miran asked to skip tests to make the op).
Hard links (C: has ~2 GB free): unchanged files -> live P26z27 folder; changed PBOs -> the sha-checked build 6 TESTONLY copies.
Never rewrite these files in place. Publish ONLY on Miran's own typed go naming P26z28. usage: make_p26z28.py OUT_NAME"""
import hashlib, json, os, shutil, sys
from pathlib import Path
DL = Path(r'C:/Users/Miran/Downloads')
BASE = DL / 'Steam-aux-release-20261128-P26z27-radiation-gozanti'
T6 = DL / 'Steam-aux-TESTONLY-20261129-build6-vwing-beesgozanti-armor-NOT-A-RELEASE' / '@41st_Kaid_Aux_Release' / 'Addons'
OUT = DL / sys.argv[1]
b = json.loads(Path(r'D:/AuxUpdater/build6/build6/build6.json').read_text(encoding='utf-8'))['pbos']
CHG = {
 'Addons/41st_Vehicles.pbo': ('41st_Vehicles', 'build 6: + Vwing (config + 3 green textures); Bees ac849bb0 Gozanti Update (Gozanti_WIP config + fnc_gozInit replaced, fnc_gozLights added); rest byte-identical'),
 'Addons/41st_Armor.pbo': ('41st_Armor', 'build 6: CT-2225House 17c4d676 + 9845eaa1: config.cpp, 5 textures added, FST_P2_BodyLower_Hex_Dirty replaced; rest byte-identical'),
 'Addons/FST_ShipScripts.pbo': ('FST_ShipScripts', 'build 5/6: FST_VehicleSpawner fnc_initVehicleData + ["V-Wing","FST_Vwing"]; rest byte-identical'),
}
def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for c in iter(lambda: f.read(8 << 20), b''): h.update(c)
    return h.hexdigest()
live = json.loads((BASE / 'publish-result.json').read_text(encoding='utf-8'))
assert live['status'] == 'Published and verified' and live['content_manifest_id'] == '8442822988496544807', live.get('content_manifest_id')
man = json.loads((BASE / 'RELEASE_MANIFEST.json').read_text(encoding='utf-8'))
assert man['file_count'] == live['file_count'] == 120 and man['total_bytes'] == live['file_size_bytes']
names = {e['file'].lower(): e for e in man['files']}
for k, (pb, _) in CHG.items():
    lv = b[pb].get('live_sha256')
    if lv: assert names[k.lower()]['sha256'] == lv, ('live sha != build base', k)
    assert sha(T6 / Path(k).name) == b[pb]['new_sha256'], k
assert not OUT.exists(), OUT
A = OUT / '@41st_Kaid_Aux_Release'
for e in man['files']:
    dst = A / e['file']; dst.parent.mkdir(parents=True, exist_ok=True)
    if e['file'] in CHG:
        pb, origin = CHG[e['file']]; src = T6 / Path(e['file']).name
        os.link(src, dst); e.update({'bytes': dst.stat().st_size, 'sha256': b[pb]['new_sha256'], 'origin': origin}); continue
    src = BASE / '@41st_Kaid_Aux_Release' / e['file']; assert src.stat().st_size == e['bytes'], e['file']
    os.link(src, dst)
for k in CHG: assert sha(A / k) == names[k.lower()]['sha256'], k
man['base_release'] = BASE.name; man['base_time_updated'] = live['time_updated']; man['base_file_size'] = live['file_size_bytes']
man['base_content_manifest_id'] = live['content_manifest_id']
man['added'] = []; man['changed'] = sorted(CHG); man['removed'] = []
man['file_count'] = len(man['files']); man['total_bytes'] = sum(e['bytes'] for e in man['files'])
man['prepared_at'] = '2026-11-29 Aux Updater (live P26z27 + build 6: V-Wing, Bees Gozanti Update, House armour); hard links; NOT engine-tested'
man['publication_status'] = 'staged variant of %s; NOT published' % BASE.name
(OUT / 'RELEASE_MANIFEST.json').write_text(json.dumps(man, indent=2), encoding='utf-8')
shutil.copyfile(BASE / 'publish_release.py', OUT / 'publish_release.py')
(OUT / 'workshop-change-note.txt').write_text('''V-Wing, Gozanti update, new armour

- Added: V-Wing escort interceptor in 41st colours, in the pilot vehicle spawner (cannon + 24 Stormfury AA missiles).
- Gozanti: AI can now detect and destroy it; spotlights for the turrets; 1 pylon slot; BRRRR mode rounds 25% faster with 5 reserves (was 3); improved handling; bigger main cannon blast with a bomb impact effect; ground lead indicator removed.
- Added: P2 helmets Clanker, Hades and Shadow, and Terra armour.
- Updated: Hex lower armour (dirty).

Let Steam finish the update before joining. Update the server and headless clients, then start a new mission.
''', encoding='utf-8')
print(json.dumps({'out': str(OUT), 'files': man['file_count'], 'bytes': man['total_bytes'], 'changed': man['changed'],
                  'delta_bytes': man['total_bytes'] - live['file_size_bytes']}))
