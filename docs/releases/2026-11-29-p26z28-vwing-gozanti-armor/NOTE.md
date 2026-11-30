# P26z28 (29 Nov 2026): V-Wing + Bees' Gozanti Update + House armour

Published 12:50 EST (2026-11-29 17:50:57Z) on Miran's typed "Freed it, Go P26z28" in the Aux Updater chat, after he asked
"Can we get it in before the op if we skip tests?". --check re-run 17:49:27Z (ready, C: 29.6 GB free after Miran freed C:\_ToDelete).
ManifestID 6711353927651314445, time_updated 1795974657, 120 files / 8,669,370,095 B (+10,092,148 vs P26z27). Verified.
Base = P26z27 (8442822988496544807). Hard links: unchanged files -> P26z27 folder; changed PBOs -> the build 6 TESTONLY copies (sha-checked).
- CHG 41st_Vehicles.pbo 591a858a: + V-Wing (FST_Vwing: escort interceptor, 41st green, cannon + 24 Stormfury AA, Vwing_config.cpp here);
  Bees ac849bb0 "Gozanti Update" (Gozanti_WIP config + fnc_gozInit replaced, fnc_gozLights added: AI-detectable/destroyable, cost 1e8,
  threat {0.9,1,1}, camo 10.4, radar/ir 1.82, armour 1000, spotlights, 1 pylon, BRRRR +25% / 5 reserves, handling, main gun AOE + bomb splash).
  The Aux Updater's own build 5 Gozanti signature patch was dropped in favour of Bees' values.
- CHG 41st_Armor.pbo fd30f8ab: CT-2225House 17c4d676 + 9845eaa1 (P2 helmets Clanker/Hades/Shadow, Terra armour + unit, Hex Lower Dirty).
- CHG FST_ShipScripts.pbo dbc69e69: ["V-Wing","FST_Vwing"] in the pilot vehicle spawner.
Checks (make_build6.py, build6.json): live == repo a088d7e2 for every touched file; LFS textures sha == oid; untouched entries byte-identical;
dupscope 0 + CfgConvert -bin on 85 + 1 config.cpp; every path the pushes add exists in the PBO; class_diff.py: 0 classes removed.
NOT ENGINE-TESTED: build 6 never booted (Miran chose to skip tests to make the 29 Nov 13:00 op). Build 5 (same V-Wing, older Gozanti)
engine runs 29 Nov 05:58-06:24 passed the V-Wing checks. OWED: build 6 probe (D:/AuxUpdater/build6/run_build6.py: V-Wing re-check,
armour look, Gozanti targeting v2) on the next Omnibus BOX OK.
PRE-EXISTING (not this release): 16 textures named by the 41st_Armor config exist in neither PBO nor repo (build6.json preexisting_missing_paths).
Rollback: Downloads/Steam-aux-ROLLBACK-to-P26z27-from-P26z28 (--check ready 17:51:27Z; publish only on Miran's typed go naming it).
Knock-on: the live server + HCs need the Steam update to P26z28.
