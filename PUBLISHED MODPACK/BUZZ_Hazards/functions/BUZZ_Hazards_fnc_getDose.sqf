// Get dose
params [["_unit", objNull, [objNull]], ["_hazard", "", ["", createHashMap]]];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {0};
_unit getVariable [(_def get "prefix") + "_dose", 0]
