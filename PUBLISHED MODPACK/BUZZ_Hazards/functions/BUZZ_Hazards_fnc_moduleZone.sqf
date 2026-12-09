// Zone module init
params [["_logic", objNull, [objNull]], ["_units", []], ["_activated", true]];
if (!_activated || isNull _logic) exitWith {};

private _cfg = configOf _logic;
private _def = [getText (_cfg >> "BUZZ_Hazards_hazard")] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {diag_log format ["[BUZZ_Hazards] %1: unknown hazard '%2'", typeOf _logic, getText (_cfg >> "BUZZ_Hazards_hazard")]};
private _p = _def get "prefix";

private _tier = if (isNumber (_cfg >> "BUZZ_Hazards_fixedTier")) then {
    getNumber (_cfg >> "BUZZ_Hazards_fixedTier")
} else {
    _logic getVariable ["Tier", _def get "defaultTier"]
};
if (_tier isEqualType "") then {_tier = parseNumber _tier};

// JIP tier
if (!isNil {_logic getVariable (_p + "_tier")}) then {_tier = _logic getVariable (_p + "_tier")};

private _condition = _logic getVariable ["Condition", "true"];

// Zone area
private _areas = (synchronizedObjects _logic) select {_x isKindOf "EmptyDetector"};
if (_areas isEqualTo []) then {
    private _oa = _logic getVariable ["objectArea", []];
    if (count _oa >= 2) then {
        _oa params ["_a", "_b", ["_angle", getDir _logic], ["_rect", false], ["_c", -1]];
        _areas = [[getPosATL _logic, _a, _b, _angle, _rect, _c]];
    } else {
        _areas = [[getPosATL _logic, 50, 50, getDir _logic, false, -1]];
    };
};

if (getNumber (_cfg >> "BUZZ_Hazards_mapWide") == 1) then {_areas = call BUZZ_Hazards_fnc_mapArea};

// Delay and duration
private _delay = 60 * ((_logic getVariable ["Delay", 0]) max 0 min 15);
private _duration = 60 * ((_logic getVariable ["Duration", 0]) max 0 min 15);
private _first = isNil {_logic getVariable (_p + "_startAt")};
if (_delay > 0 && {_first}) then {_logic setVariable [_p + "_active", false]};

[_def, _logic, _tier, _areas, _condition] call BUZZ_Hazards_fnc_addZone;
if (isServer && {_first}) then {
    if (_delay > 0 || {_duration > 0}) then {[_logic, _def get "id", _delay, _duration, false] call BUZZ_Hazards_fnc_scheduleZone};

    // Warning
    private _warn = _logic getVariable ["WarningText", ""];
    if ((_logic getVariable ["Warning", false]) && {_warn != ""}) then {
        [_warn, _logic getVariable ["WarningColour", 2], 0, 15, 0, getPosATL _logic, 0, true, _delay] call BUZZ_Hazards_fnc_warning;
    };
};
