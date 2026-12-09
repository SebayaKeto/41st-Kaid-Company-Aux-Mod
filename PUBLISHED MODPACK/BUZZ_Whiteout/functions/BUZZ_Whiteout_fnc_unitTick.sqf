// Unit tick
params ["_unit", "_def", "_state"];
private _now = CBA_missionTime;
private _dt = _state get "dt";
private _veh = objectParent _unit;
private _V = {missionNamespace getVariable _this};
private _dose = _state getOrDefault ["dose", 0];

// Wet clothes
if (isNull _veh && {surfaceIsWater getPosASL _unit} && {((getPosASLW _unit) select 2) < -0.5}) then {
    _unit setVariable ["BUZZ_Whiteout_wetUntil", _now + 60 * (["BUZZ_Whiteout_wetMinutes", 5] call _V)];
};

// Fires and heaters
private _r = ["BUZZ_Whiteout_fireRadius", 5] call _V;
private _heat = ["BUZZ_Whiteout_heatList", []] call _V;
private _fire = _r > 0 && {
    ((nearestObjects [_unit, [], _r]) findIf {inflamed _x}) > -1
    || {_heat isNotEqualTo [] && {(nearestObjects [_unit, _heat, _r]) isNotEqualTo []}}
};
_unit setVariable ["BUZZ_Whiteout_warm", _fire];
private _warm = 0;
if (_fire) then {
    _warm = ["BUZZ_Whiteout_fireWarmRate", 0.1] call _V;
    _unit setVariable ["BUZZ_Whiteout_wetUntil", -1];
};

// Vehicle warming
if (!isNull _veh && {_dose < (["BUZZ_Whiteout_vehicleRecoverBelow", 75] call _V)}) then {
    _warm = _warm max (["BUZZ_Whiteout_vehicleWarmRate", 0.25] call _V);
};

// Movement warming
if (isNull _veh && {speed _unit > 3} && {(_state getOrDefault ["exposureRate", 0]) <= 0}
    && {_dose < (["BUZZ_Whiteout_moveRecoverBelow", 30] call _V)}) then {
    _warm = _warm + (["BUZZ_Whiteout_moveWarmRate", 0.05] call _V);
};

// Battery warming
if (_dose < (["BUZZ_Whiteout_sickThreshold", 75] call _V) && {_now < (_unit getVariable ["BUZZ_Whiteout_batteryUntil", -1])}) then {
    private _tier = _state getOrDefault ["tier", -1];
    if (_tier < 0) then {_warm = _warm + (["BUZZ_Whiteout_batteryWarm", 0.1] call _V)};
    if (_tier in [0, 1]) then {_warm = _warm + (_state getOrDefault ["exposureRate", 0])};
};

if (_warm > 0 && {_dose > 0}) then {
    _dose = (_dose - _warm * _dt) max 0;
    _unit setVariable ["BUZZ_Whiteout_dose", _dose];
};

// Breath vapour
private _breath = (_state getOrDefault ["tier", -1]) >= 1 || {_dose >= (["BUZZ_Whiteout_breathFrom", 10] call _V)};
if ((_unit getVariable ["BUZZ_Whiteout_inCold", false]) isNotEqualTo _breath) then {_unit setVariable ["BUZZ_Whiteout_inCold", _breath, true]};

// Cold slips
private _slip = ["BUZZ_Whiteout_slipChance", 1] call _V;
if (_slip > 0 && {_dose >= (["BUZZ_Whiteout_slipFrom", 75] call _V)}) then {
    private _move = [_unit] call BUZZ_Whiteout_fnc_moveState;
    if (_move > 0 && {random 100 < _slip * _move * _dt}) then {[_unit] call BUZZ_Whiteout_fnc_slip};
};

// AI speed
if (!isPlayer _unit) then {[_unit, false] call BUZZ_Whiteout_fnc_applySpeed};
