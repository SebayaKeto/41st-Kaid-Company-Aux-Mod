// Treat
params ["_unit", "_hazard", "_key", ["_medic", objNull]];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0 || {!local _unit}) exitWith {};
private _idx = (_def get "treatments") findIf {(_x get "key") == _key};
if (_idx < 0) exitWith {};
private _t = (_def get "treatments") select _idx;
private _p = _def get "prefix";
private _V = BUZZ_Hazards_fnc_val;
private _dose = _unit getVariable [_p + "_dose", 0];
private _fatal = _dose > ([_t, "fatalDose", 101] call _V);
private _mult = [1, [_t, "fatalEffect", 1] call _V] select _fatal;

switch (_t getOrDefault ["type", ""]) do {
    case "timed": {
        _unit setVariable [_t get "var", CBA_missionTime + ([_t, "duration", 300] call _V), true];
    };
    case "flush": {
        _unit setVariable [_t get "var", [
            CBA_missionTime,
            ([_t, "fastAmount", 0] call _V) * _mult, ([_t, "fastSeconds", 10] call _V) max 0.1,
            ([_t, "slowAmount", 0] call _V) * _mult, ([_t, "slowSeconds", 300] call _V) max 0.1
        ], true];
    };
    case "instant": {
        [_unit, _def, _dose - ([_t, "amount", 0] call _V) * _mult, -1, false] call BUZZ_Hazards_fnc_setDose;
    };
};

private _pain = [_t, "pain", 0] call _V;
if (_pain > 0 && {!isNil "ace_medical_fnc_adjustPainLevel"}) then {
    [_unit, _pain] call ace_medical_fnc_adjustPainLevel;
};
if ("onTreat" in _t) then {[_unit, _def, _t, _medic] call (_t get "onTreat")};
