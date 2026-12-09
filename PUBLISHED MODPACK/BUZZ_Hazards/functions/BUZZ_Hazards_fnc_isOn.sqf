// Is hazard on
params [["_hazard", "", ["", createHashMap]]];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
count _def > 0
&& {[_def, "enabled", true] call BUZZ_Hazards_fnc_val}
&& {!(missionNamespace getVariable ["BUZZ_Hazards_off_" + (_def get "id"), false])}
