// Describe dose
params ["_hazard", ["_dose", 0]];
private _levels = ([_hazard] call BUZZ_Hazards_fnc_def) getOrDefault ["doseLevels", []];
private _idx = _levels findIf {_dose < (_x select 0)};
if (_idx < 0) then {_idx = (count _levels) - 1};
if (_idx < 0) exitWith {["", "#ffffff", [1, 1, 1, 1]]};
(_levels select _idx) params ["", "_label", "_hex", "_rgba"];
[_label, _hex, _rgba]
