// Set dose
params [["_unit", objNull, [objNull]], ["_hazard", "", ["", createHashMap]], ["_dose", 0, [0]], ["_sickRate", -1, [0]], ["_clear", true, [true]]];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (isNull _unit || {count _def == 0}) exitWith {};
if (!local _unit) exitWith {["BUZZ_Hazards_setDoseLocal", [_unit, _def get "id", _dose, _sickRate, _clear], _unit] call CBA_fnc_targetEvent};
private _p = _def get "prefix";
_dose = 0 max _dose min 100;
_unit setVariable [_p + "_body", _unit, true];
_unit setVariable [_p + "_dose", _dose, true];
_unit setVariable [_p + "_dosePub", _dose];
if (_sickRate >= 0) then {_unit setVariable [_p + "_sickRate", _sickRate, true]};

// Trend reset
if (_clear) then {_unit setVariable [_p + "_trendRate", 0]};
if (isPlayer _unit || {!isNil {_unit getVariable (_p + "_trend")}}) then {_unit setVariable [_p + "_trend", [_dose, [0, _unit getVariable [_p + "_trendRate", 0]] select !_clear, CBA_missionTime], true]};

if (_dose <= 0) then {
    _unit setVariable [_p + "_sickRate", 0, true];
    if (_clear) then {{
        if ((_x getOrDefault ["type", ""]) == "timed") then {_unit setVariable [_x get "var", -1, true]};
        if ((_x getOrDefault ["type", ""]) == "flush") then {_unit setVariable [_x get "var", nil, true]};
    } forEach (_def get "treatments")};
};
