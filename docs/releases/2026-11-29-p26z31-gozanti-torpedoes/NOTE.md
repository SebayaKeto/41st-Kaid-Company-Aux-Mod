# P26z31 (29 Nov 2026): Gozanti proton torpedoes

Published 18:46 EST (2026-11-29 23:46:58Z) on Miran's typed "Go P26z31", after "We need to push what we can, even if its untested
within 10 mins". --check re-run 23:46:16Z. ManifestID 3711762974620614498, time_updated 1795996018, 120 files / 8,669,374,517 B. Verified.
Base = P26z30 (3206586124029658317). FST_Saber_Handling 21876621 and BUZZ_Radiation c2aa4107 carried unchanged.

- CHG 41st_Vehicles.pbo 9781b5a1: Gozanti_WIP config = Bees ec0992d7 ("Replaced x1 Pylon with a rack of x2 Proton Torpedoes")
  + our camouflage 100 / visualTargetSize 1 (Gozanti_WIP_config.cpp here). Other 455 entries byte-identical.
- Checks: live P26z30 Gozanti config == ac849bb0 + our camouflage edit (so the merge is exact). FST_1Rnd_Proton_Torpedo and
  FST_Proton_Torpedo_Weapon are defined in NEWLAAT (CfgPatches FST_LAAT, already in the Gozanti's requiredAddons).
  dupscope 0, CfgConvert -bin OK.
- NOT ENGINE-TESTED.

Rollback: Downloads/Steam-aux-ROLLBACK-to-P26z30-from-P26z31 (--check 23:47:36Z; publish only on Miran's typed go naming it).
OWED after the op: Gozanti targeting probes (D:/AuxUpdater/gozcand/run_gozprobe.py z30 / z28) and the Saber in-water turn test (v12).
Repo source still lacks the Aux Updater's own edits (Gozanti camouflage, BUZZ_Radiation, FST_Saber_Handling); the records hold them.
