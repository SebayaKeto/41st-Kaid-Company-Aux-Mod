# P26z30 (29 Nov 2026): Raider water handling

Published 17:29 EST (2026-11-29 22:29:23Z) on Miran's typed "Go P26z30". --check re-run 22:28:42Z.
ManifestID 3206586124029658317, time_updated 1795991363, 120 files / 8,669,374,820 B (+195 vs P26z29). Verified.
Base = P26z29 (6459319898976426805).

- CHG FST_Saber_Handling.pbo 21876621: Raider (FST_Vehicle_Land_SabreAPC) canFloat=0, on top of the P26z29 content
  (FST_Saber_Handling_config.cpp here; built by make_handling30.py nofloat).

Why (Miran: "it lost turning and movement control in the water on Suddra and just skidded"):
- v10 turn test (water_tests/probe_template_v10.sqf) on Suddra. The player sits in the commander seat and orders the AI driver with
  sendSimpleCommand. Turns on dry ground first, then left/right/straight in 0.8 m and 2.7 m water.
- Live Raider (canFloat=1, water damping 0.08/0.12/0.35): in water it locks into a constant ~41 deg/s spin whatever the order,
  with 1.5 m/s sideways slip. The Saber-drag variant (damping 10/10/5) does exactly the same.
- No-float variant: straightens and holds a line at 58-72 km/h at 0.8 and 2.7 m, engine on (maxFordingDepth 8). Picked.
- Confirmed on the live release (run 1, 18:29): about 68 km/h in 0.8 m water, about 10 deg/s when ordered straight, turns when ordered.
- Side effect: the hull sits low in pools deeper than about 2 m (turned-out crew).

Earlier straight-line water tests (v5/v6/v7, same folder) never reproduced it: on clear crossings both live vehicles pass at every depth.
Harness lessons: AI waypoints and setDriveOnPath avoid water; player cruise control never applied throttle; straight-line drives
hit stumps and trees (artefacts, not results).
Test-only mod water_tests/KAID_FordTest_config.cpp (variant classes, never published).

Rollback: Downloads/Steam-aux-ROLLBACK-to-P26z29-from-P26z30 (superseded).
