// Update unit
params ["_unit", "_def", "_exposure", "_dt"];
_exposure params ["_tier", "_safe", "_decon"];
private _p = _def get "prefix";
private _now = CBA_missionTime;

// Idle AI
if (
    _tier < 0 && {!_safe} && {!_decon} && {!isPlayer _unit}
    && {(_unit getVariable [_p + "_lastTier", -1]) == -1}
    && {(_unit getVariable [_p + "_dose", 0]) <= 0}
) exitWith {};

// Fresh body check
if !((_unit getVariable [_p + "_body", objNull]) isEqualTo _unit) then {
    private _tag = toLower (_p + "_");
    {
        if (_tag in toLower _x) then {_unit setVariable [_x, nil, true]};
    } forEach allVariables _unit;
    _unit setVariable [_p + "_body", _unit, true];
};

// Decontamination tents
private _tentRate = [_def, "tentRate", 0] call BUZZ_Hazards_fnc_val;
private _tentList = [_def, "tentClasses", []] call BUZZ_Hazards_fnc_val;
private _inTent = _tentRate > 0 && {_tentList isNotEqualTo []} && {isPlayer _unit || {_tier >= 0} || {(_unit getVariable [_p + "_dose", 0]) > 0}} && {
    (nearestObjects [_unit, _tentList, 10]) findIf {
        private _tent = _x;
        // Tent footprint
        (toLower typeOf _tent) in _tentList && {
        (boundingBoxReal _tent) params ["_p1", "_p2"];
        private _centre = _tent modelToWorld ((_p1 vectorAdd _p2) vectorMultiply 0.5);
        _unit inArea [_centre, (abs ((_p2 select 0) - (_p1 select 0))) / 2, (abs ((_p2 select 1) - (_p1 select 1))) / 2, getDir _tent, true, -1]}
    } > -1
};
_unit setVariable [_p + "_exposure", [_tier, _safe, _decon || _inTent]];

private _gear = [_unit, _def] call BUZZ_Hazards_fnc_gearLevel;
_unit setVariable [_p + "_gear", _gear];

// Vehicle shielding
private _inVehicle = !isNull objectParent _unit || {_tier >= 0 && {[_def, "meter", true] call BUZZ_Hazards_fnc_val} && {
    private _hits = lineIntersectsSurfaces [getPosASL _unit vectorAdd [0, 0, 0.3], getPosASL _unit vectorAdd [0, 0, -1.2], _unit, objNull, true, 1, "GEOM", "FIRE"];
    _hits isNotEqualTo [] && {
        private _obj = (_hits select 0) select 2;
        !isNull _obj && {_obj isKindOf "AllVehicles"} && {!(_obj isKindOf "Man")}
    }
}};

// Shielding
private _rawTier = _tier;
if (_safe || _decon || _inTent) then {_tier = -1};

// Tier change hook
private _lastTier = _unit getVariable [_p + "_lastTier", -1];
if (_lastTier != _tier) then {
    _unit setVariable [_p + "_lastTier", _tier];
    if ("onTierChange" in _def) then {[_unit, _def, _lastTier, _tier] call (_def get "onTierChange")};
};

// Field only hazards
if !([_def, "meter", true] call BUZZ_Hazards_fnc_val) exitWith {
    if ("onUnitTick" in _def) then {
        [_unit, _def, createHashMapFromArray [["tier", _tier], ["rawTier", _rawTier], ["safe", _safe], ["decon", _decon || _inTent], ["gear", _gear], ["inVehicle", _inVehicle], ["dt", _dt]]] call (_def get "onUnitTick");
    };
};

private _dose = _unit getVariable [_p + "_dose", 0];
private _doseStart = _dose;
private _sickRate = _unit getVariable [_p + "_sickRate", 0];

// Active treatments
private _treatments = _def get "treatments";
private _timed = _treatments select {(_x getOrDefault ["type", ""]) == "timed" && {_now < (_unit getVariable [_x get "var", -1])}};
private _treated = _timed isNotEqualTo [];

// Vehicle pause option
private _vehiclePause = _inVehicle && {[_def, "vehiclePausesSickness", false] call BUZZ_Hazards_fnc_val};

private _exposureRate = 0;
if (_tier >= 0) then {
    private _tierDef = (_def get "tiers") select _tier;
    private _rate = 100 / (60 * (([_tierDef, "minutesToFull", 15] call BUZZ_Hazards_fnc_val) max 0.001));
    if ("rateCode" in _tierDef) then {_rate = [_unit, _def, _rate] call (_tierDef get "rateCode")};
    private _mult = [
        1,
        1 - ([_tierDef, "gearPartial", 0] call BUZZ_Hazards_fnc_val),
        1 - ([_tierDef, "gearFull", 0] call BUZZ_Hazards_fnc_val)
    ] select _gear;
    if (_inVehicle) then {_mult = _mult * (1 - ([_def, "vehicleProtection", 0] call BUZZ_Hazards_fnc_val))};
    {_mult = _mult * (1 - ([_x, "zoneReduction", 0] call BUZZ_Hazards_fnc_val))} forEach _timed;
    _exposureRate = _rate * _mult;
};
_unit setVariable [_p + "_exposureRate", _exposureRate];

private _threshold = [_def, "sickThreshold", 101] call BUZZ_Hazards_fnc_val;
if (_exposureRate > 0) then {
    _dose = _dose + _exposureRate * _dt;
    _sickRate = _sickRate max _exposureRate;
} else {
    switch (true) do {
        case (_decon): {
            _dose = _dose - (100 / (60 * ([_def, "deconMinutes", 2] call BUZZ_Hazards_fnc_val))) * _dt;
        };
        case (_inTent): {
            _dose = _dose - _tentRate * _dt;
        };
        case (_treated && {_dose < ([_timed select 0, "clearBelow", 101] call BUZZ_Hazards_fnc_val)}): {
            _dose = _dose - (100 / (60 * ([_timed select 0, "clearMinutes", 10] call BUZZ_Hazards_fnc_val))) * _dt;
        };
        case (_vehiclePause): {};
        case (_dose >= _threshold && {_sickRate > 0}): {
            // Untreated progression
            _dose = _dose + _sickRate * ([_def, "progressOutside", 0] call BUZZ_Hazards_fnc_val) * _dt;
        };
        default {
            if ([_def, "naturalRecovery", true] call BUZZ_Hazards_fnc_val) then {
                _dose = _dose - ((_threshold min 100 max 1) / (60 * ([_def, "recoveryMinutes", 20] call BUZZ_Hazards_fnc_val))) * _dt;
            };
        };
    };
};

// Flush treatments
{
    if ((_x getOrDefault ["type", ""]) == "flush") then {
        private _var = _x get "var";
        private _flush = _unit getVariable [_var, []];
        if (_flush isNotEqualTo []) then {
            _flush params ["_start", "_fastAmount", "_fastTime", "_slowAmount", "_slowTime"];
            private _t = _now - _start;
            private _clear = 0;
            if (_t < _fastTime) then {_clear = _clear + _fastAmount / _fastTime};
            if (_t < _slowTime) then {_clear = _clear + _slowAmount / _slowTime};
            _dose = _dose - _clear * _dt;
            if (_t >= (_fastTime max _slowTime)) then {_unit setVariable [_var, nil, true]};
        };
    };
} forEach _treatments;

_dose = 0 max _dose min 100;
if (_dose <= 0) then {_sickRate = 0};
_unit setVariable [_p + "_sickRate", _sickRate];
_unit setVariable [_p + "_dose", _dose];

// Publish dose
private _pub = _unit getVariable [_p + "_dosePub", 0];
private _pubDose = false;
if (abs (_dose - _pub) >= ([10, 2] select isPlayer _unit) || {_dose == 0 && {_pub != 0}} || {_dose >= 100}) then {
    _pubDose = _dose != _pub;
    _unit setVariable [_p + "_dose", _dose, true];
    _unit setVariable [_p + "_sickRate", _sickRate, true];
    _unit setVariable [_p + "_dosePub", _dose];
};

if ("onUnitTick" in _def) then {
    [_unit, _def, createHashMapFromArray [["tier", _tier], ["rawTier", _rawTier], ["safe", _safe], ["decon", _decon || _inTent], ["gear", _gear], ["inVehicle", _inVehicle], ["dt", _dt], ["dose", _dose], ["exposureRate", _exposureRate], ["treated", _treated]]] call (_def get "onUnitTick");
};

// Dose trend
if (isPlayer _unit && {_dt > 0}) then {
    private _after = _unit getVariable [_p + "_dose", 0];
    private _measured = (_after - _doseStart) / _dt;
    private _ema = _unit getVariable [_p + "_trendRate", 0];
    if (_measured > -0.6 && {_measured < 1.5}) then {_ema = _ema * 0.7 + _measured * 0.3};
    if (abs _ema < 0.0005) then {_ema = 0};
    _unit setVariable [_p + "_trendRate", _ema];
    private _old = (_unit getVariable [_p + "_trend", [0, 0, 0]]) select 1;
    if (_pubDose || {(_ema > 0) isNotEqualTo (_old > 0)} || {(_ema < 0) isNotEqualTo (_old < 0)} || {abs (_ema - _old) > (((0.2 * abs _old) min 0.01) max 0.0005)}) then {
        _unit setVariable [_p + "_trend", [_after, _ema, _now], true];
    };
};

if (_dose >= 100) exitWith {
    if ([_def, "lethal", true] call BUZZ_Hazards_fnc_val) then {
        [_unit, _def getOrDefault ["causeOfDeath", "Hazard exposure"]] call BUZZ_Hazards_fnc_kill;
    } else {
        if ("onFull" in _def) then {[_unit, _def, _dt] call (_def get "onFull")};
        [_unit, _def, _dose, _dt] call BUZZ_Hazards_fnc_effects;
    };
};

[_unit, _def, _dose, _dt] call BUZZ_Hazards_fnc_effects;
