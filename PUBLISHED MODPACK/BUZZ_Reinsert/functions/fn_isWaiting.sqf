params ["_unit"];
(missionNamespace getVariable ["BUZZ_Reinsert_queue", []]) findIf { (_x select 0) isEqualTo _unit } > -1
