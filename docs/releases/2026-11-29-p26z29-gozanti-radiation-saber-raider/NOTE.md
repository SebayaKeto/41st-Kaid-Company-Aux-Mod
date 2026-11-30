# P26z29 (29 Nov 2026): Gozanti spotting, radiation fixes, Saber fording, Raider suspension

Published 17:17 EST (2026-11-29 22:17:07Z) on Miran's typed "Go P26z29" in the Aux Updater chat. --check re-run 22:15:59Z.
ManifestID 6459319898976426805, time_updated 1795990627, 120 files / 8,669,374,625 B (+4,530 vs P26z28). Verified.
Base = P26z28 (6711353927651314445). Hard links for unchanged files; the 3 changed PBOs copied from sha-checked D: builds.
Contents picked by Miran: "Gozanti + radiation", "And the raider fix too", "and saber".

- CHG 41st_Vehicles.pbo e048f11d: Gozanti_WIP config camouflage 10.4 -> 100, + visualTargetSize 1 (Gozanti_WIP_config.cpp here).
  Why: Miran confirmed the server and HCs ran P26z28 and AI still ignored the Gozanti; camouflage 10.4 is close to a tank's value.
  Bees' threat {0.9,1,1}, cost 1e8 and radar/IR 1.82 are kept. Other 455 entries byte-identical. NOT engine-tested.
- CHG BUZZ_Radiation.pbo c2aa4107 (radiation/ here: the 3 edited files):
  - Miran: "Respawn needs to be made a decon zone or people will spawn and die endlessly". getExposure: within respawnDeconRadius
    (new CBA setting, default 75 m) of any respawn* marker or BIS respawn position = decontamination zone. Positions cached for 10 s.
  - Miran: "Bacta tanks remove all radiation currently". The ace_medical_treatment_fullHealLocalMod handler now clears the dose
    only if the new setting fullHealClears is on (default off).
  - Live PBO == repo source for all 38 source files before the edit. Other 47 entries byte-identical.
- CHG FST_Saber_Handling.pbo b3c03626 (FST_Saber_Handling_config.cpp here):
  - FST_Saber maxFordingDepth=2 (3AS base value; 41st_Vehicles sets 0.5).
  - Raider (FST_Vehicle_Land_SabreAPC) wheels L2-L7/R2-R7: maxDroop/maxCompression 0.15, spring 1,650,000, damper 105,000. Sized for its
    in-game mass of 80,834 kg (measured). Live had 4 cm travel and a 28,000 spring, so it sat bottomed out.

Engine checks, all on Omnibus BOX OKs; test harness in ../2026-11-29-p26z30-raider-water/water_tests:
- Raider suspension (v9, 17:16): crater pond, 0.8 m and 1.6 m all pass; ride height same as live, level, no jitter.
- Radiation (run 1, 18:29, on live P26z30, which carries this PBO unchanged): lethal zone dose 1.1 -> 4.4; at a respawn point
  4.4 -> 0; a full heal kept the dose (2.2 -> 2.8, not 0). PASS.
- Saber fording: straight-line crossings at 0.6, 0.8 and 1.6-2.2 m pass both with and without the 2 m value. In-water turning not measured.

Rollback: Downloads/Steam-aux-ROLLBACK-to-P26z28-from-P26z29 (superseded by later releases).
