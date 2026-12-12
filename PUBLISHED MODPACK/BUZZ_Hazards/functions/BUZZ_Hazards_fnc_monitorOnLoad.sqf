// Monitor onLoad
params ["_display", "_hazard"];
private _list = (uiNamespace getVariable ["BUZZ_Hazards_monitorDisplays", []]) select {!isNull (_x select 0)};
_list pushBackUnique [_display, _hazard];
uiNamespace setVariable ["BUZZ_Hazards_monitorDisplays", _list];

// Hazard not registered yet
if (isNil "BUZZ_Hazards_registry") exitWith {};
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {};

[_def, [_def] call BUZZ_Hazards_fnc_playerHasDevice] call BUZZ_Hazards_fnc_updateMonitor;
call BUZZ_Hazards_fnc_updateRadar;
