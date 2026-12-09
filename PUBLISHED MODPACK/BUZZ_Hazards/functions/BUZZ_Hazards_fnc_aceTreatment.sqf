// ACE treatment callback
params ["_medic", "_patient", "_bodyPart", "_classname"];
private _entry = (missionNamespace getVariable ["BUZZ_Hazards_aceActions", createHashMap]) getOrDefault [toLower _classname, []];
if (_entry isEqualTo []) exitWith {diag_log format ["[BUZZ_Hazards] no hazard treatment for ACE action %1", _classname]};
_entry params ["_id", "_key"];
["BUZZ_Hazards_treatLocal", [_patient, _id, _key, _medic], _patient] call CBA_fnc_targetEvent;
