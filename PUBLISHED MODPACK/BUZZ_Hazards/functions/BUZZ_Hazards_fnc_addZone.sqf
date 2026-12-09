// Add zone
params [
    ["_hazard", "", ["", createHashMap]],
    ["_zone", objNull, [objNull]],
    ["_tier", -99, [0, ""]],
    ["_areas", [], [[], "", objNull]],
    ["_condition", "true", ["", {}]]
];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (isNull _zone || {count _def == 0}) exitWith {objNull};
private _p = _def get "prefix";

if (_tier isEqualTo -99) then {_tier = _def get "defaultTier"};
_tier = [_def, _tier] call BUZZ_Hazards_fnc_parseTier;

if !(_areas isEqualType []) then {_areas = [_areas]};
// Single area
if (count _areas > 0 && {(_areas select 0) isEqualType [] && {count _areas >= 3} && {(_areas select 1) isEqualType 0}}) then {_areas = [_areas]};
if (_areas isEqualTo []) then {_areas = [_zone]};

if (_condition isEqualType "") then {
    _condition = if (_condition == "") then {{true}} else {compile _condition};
};

_zone setVariable ["BUZZ_Hazards_hazard", _def get "id"];
_zone setVariable [_p + "_tier", _tier];
_zone setVariable [_p + "_areas", _areas];
_zone setVariable [_p + "_condition", _condition];
if (isNil {_zone getVariable (_p + "_active")}) then {_zone setVariable [_p + "_active", true]};

(missionNamespace getVariable [_p + "_zones", []]) pushBackUnique _zone;
_zone
