# P26z27 (28 Nov 2026): Bacta awake-only + Bees' radiation fixes + Gozanti (WIP)

Published 12:22 EST (2026-11-28 17:22:07Z) on Miran's typed "Publish now" in the Aux Updater chat. That was his answer to "publish P26z27 now?", after "Go P26z27 if it passes"; the earlier probe had not passed cleanly (see below). --check ran at 17:21:03Z, right before, and still showed P26z26 as live (time_updated 1795793358). ManifestID 8442822988496544807, time_updated 1795886527, 120 files / 8,659,277,947 B (+17,730 vs P26z26). Verified.
Base = P26z26 (8502866253138205417). Staged on Miran's "No we need everything ASAP" (everything on GitHub main not yet live). Real copies of every file.
- CHG 41st_Medical.pbo 79f0ebf9 (1,911 B; was 87945d72): Bacta rule v2, from Miran typed 28 Nov: "Bacta shouldnt work if youre uncon/downed".
  - FST_Bacta_Tank condition = alive + AWAKE (not ACE_isUnconscious) + all bleeding stopped + medic still. Anywhere (treatmentLocations 0); no vitals check.
  - Replaces P26z25's "Bandaged, even if down" (live 25-28 Nov). config.cpp only (make_bacta27.py; patched config 41st_Medical_config.cpp.patched).
- CHG BUZZ_Radiation.pbo 6104cea7 (was the live 6764d96a build): Bees' c4c70526 + 4dc9efe5 + a1481741.
  - The radiation rework.
  - The PAK dose limit (BUZZ_Radiation_pakMaxDose, default 25).
  - The death-loop fix (the dose clears on death / fresh body).
  - The new compat_fstmedical: Bees' file put back the old isInStableCondition Bacta rule, so it is MERGED here = Bacta rule v2 AND dose < limit.
  - Changes are on top of the live PBO; every changed entry was asserted equal to the 6764d96a file first (make_p27parts.py).
- CHG 41st_Vehicles.pbo 97b4744b: Bees' 47c3b9f5 "[WIP] Gozanti" (Gozanti_WIP, 10 files added).
  - Every other entry is byte-identical to the live PBO, including the live P26z13 Saber fix that the repo source lacks.
  - Bees' note: it needs MP testing and feedback.

Checks: dupscope 0 + CfgConvert -bin on all 88 config.cpp files of the two rebuilt PBOs; CfgFunctions paths exist; read-back: untouched entries byte-identical; 41st_Medical: only config.cpp differs, CfgConvert read-back.

Engine probe, 28 Nov 11:38-11:41 (Omnibus BOX OK; test/run_p26z27.py, verdict_p26z27.json; probe test/P27Probe_initPlayerLocal_v1run.sqf, 71-mod list). It ran on the FIRST P26z27 build, which had Bacta v1 (down allowed) in the compat:
- Functional cases all PASS: bleeding + down = no Bacta; bandaged + down = yes (v1); dose 60 = no; heal (blood 6, wounds 2 -> 0); death clears the dose (80 -> 0); bandaged + awake = yes; Gozanti spawns with driver seat and 2 turrets. Config source for FST_Bacta_Tank = FST_Medical + BUZZ_Radiation_Compat_FSTMedical.
- NOT clean: 272 'Warning Message' lines (P26z25/P26z26 runs: 0), all after Starting mission; the client joined on attempt 1.
  - 198 came at 11:40:26 when the Zeus/curator screen opened (cause unknown; the probe does not open it). They name other mods' entries (DBA O_DBA_CISOOM_F, tke_ext textures, SWLG_GAR_tanks, lsb holograms) and CfgEditorCategories.FST_Faction, which ~700 live units use.
  - 64 are ACE 3.21.4 (updated 28 Nov 04:29) ace_nightvision_title Hexes/Mask x/y/w/h.
  - None of the 3 rebuilt PBOs contains ace_nightvision, RscTitles or curator config.
  - The Omnibus called it a publish blocker; Miran published over it.
  - OWED: the A/B (test/run_ab.py z26|z27, probe test/P27ProbeZ_initPlayerLocal_ab.sqf, Zeus opened on purpose in both; also checks bandaged + down = NO under v2).
- The rebuilt (v2) P26z27 was not engine-run before publish.

Knock-on: the live server + 4 HCs need P26z27 before the Sat 28 Nov 13:00 op (routed to the Omnibus at 12:22). The op missions were tested on P26z26.
Rollback: Downloads/Steam-aux-ROLLBACK-to-P26z26-from-P26z27 (--check 17:22:40Z; publish only on Miran's typed go naming it).
Superseded: the first (v1 Bacta) P26z27 folder, renamed Steam-aux-SUPERSEDED-20261128-P26z27-bacta-downed-DO-NOT-PUBLISH.
Repo: the source folders (41st_Medical, BUZZ_Radiation compat_fstmedical) are NOT updated to the published configs yet; local main also lacks origin's 47c3b9f5.
