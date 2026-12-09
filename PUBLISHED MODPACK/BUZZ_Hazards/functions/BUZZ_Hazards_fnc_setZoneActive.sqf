// Set zone active
params [["_zone", objNull, [objNull]], ["_active", true, [true]], ["_hazard", "", ["", createHashMap]]];
if (isNull _zone) exitWith {};
if (_hazard isEqualTo "") then {_hazard = _zone getVariable ["BUZZ_Hazards_hazard", ""]};
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {};
_zone setVariable [(_def get "prefix") + "_active", _active, netId _zone != "0:0"];
