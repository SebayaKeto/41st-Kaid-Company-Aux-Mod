// Has device
params ["_unit", "_hazard"];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {false};
[_unit, [_def, "detectionItems", []] call BUZZ_Hazards_fnc_val] call BUZZ_Hazards_fnc_hasItem
