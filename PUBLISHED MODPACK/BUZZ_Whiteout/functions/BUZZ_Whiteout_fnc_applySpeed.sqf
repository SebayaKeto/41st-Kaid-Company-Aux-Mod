// Apply speed
params ["_unit", ["_reloading", false]];
private _V = {missionNamespace getVariable _this};
private _coef = 1;
if (alive _unit && {["cold"] call BUZZ_Hazards_fnc_isOn}) then {
    private _dose = _unit getVariable ["BUZZ_Whiteout_dose", 0];
    if (CBA_missionTime >= (_unit getVariable ["BUZZ_Whiteout_cocoaUntil", -1])) then {
        _coef = switch (true) do {
            case (_dose >= (["BUZZ_Whiteout_crawlFrom", 95] call _V)): {["BUZZ_Whiteout_crawlSpeed", 0.25] call _V};
            case (_dose >= (["BUZZ_Whiteout_slowFrom", 20] call _V)): {["BUZZ_Whiteout_slowSpeed", 0.85] call _V};
            default {1};
        };
    };
    if (_reloading && {_dose >= (["BUZZ_Whiteout_reloadFrom", 35] call _V)}) then {
        _coef = _coef * (["BUZZ_Whiteout_reloadSpeed", 0.65] call _V);
    };
};
if (alive _unit && {isPlayer _unit} && {_unit getVariable ["BUZZ_Blizzard_in", false]} && {["blizzard"] call BUZZ_Hazards_fnc_isOn}) then {
    _coef = _coef * (["BUZZ_Blizzard_speed", 0.85] call _V);
};
private _last = _unit getVariable ["BUZZ_WO_animCoef", 1];
if (abs (_coef - _last) > 0.005) then {
    _unit setVariable ["BUZZ_WO_animCoef", _coef];
    [_unit, _coef] remoteExecCall ["setAnimSpeedCoef", 0];
};
