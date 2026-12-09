// Can see temperature
params ["_unit"];
private _who = missionNamespace getVariable ["BUZZ_Whiteout_exactTemp", 1];
if (_who == 0) exitWith {true};
if (isNil "ace_common_fnc_isMedic") exitWith {true};
[_unit, _who] call ace_common_fnc_isMedic
