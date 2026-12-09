// ACE scan callback
params ["_medic", "_patient", "_bodyPart", "_classname"];
private _entry = (missionNamespace getVariable ["BUZZ_Hazards_aceActions", createHashMap]) getOrDefault [toLower _classname, []];
if (_entry isEqualTo []) exitWith {};
[_medic, _patient, _entry select 0] call BUZZ_Hazards_fnc_scan;
