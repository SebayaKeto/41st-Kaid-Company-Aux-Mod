// Remove zone
params [["_zone", objNull, [objNull]], ["_hazard", "", ["", createHashMap]]];
if (_hazard isEqualTo "") then {_hazard = _zone getVariable ["BUZZ_Hazards_hazard", ""]};
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {};
private _var = (_def get "prefix") + "_zones";
missionNamespace setVariable [_var, (missionNamespace getVariable [_var, []]) - [_zone]];
