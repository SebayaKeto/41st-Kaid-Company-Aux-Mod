// Clear frozen condensate
params ["_unit", ["_weapon", ""], ["_instant", false]];
private _clear = {
    params ["_unit", "_weapon"];
    private _frozen = _unit getVariable ["BUZZ_Whiteout_frozenWeapons", []];
    _frozen = if (_weapon == "") then {[]} else {_frozen - [_weapon]};
    _unit setVariable ["BUZZ_Whiteout_frozenWeapons", _frozen];
    if (_frozen isEqualTo []) then {
        private _id = _unit getVariable ["BUZZWO_frozenActionID", -1];
        if (_id != -1) then {[_unit, "DefaultAction", _id] call ace_common_fnc_removeActionEventHandler};
        _unit setVariable ["BUZZWO_frozenActionID", -1];
    };
};
if (_instant) exitWith {[_unit, _weapon] call _clear};

private _action = getText (configFile >> "CfgWeapons" >> _weapon >> "reloadAction");
if (_action != "") then {[_unit, _action, 1] call ace_common_fnc_doGesture};
[4, [_unit, _weapon, _clear], {
    (_this select 0) params ["_unit", "_weapon", "_clear"];
    [_unit, _weapon] call _clear;
    ["Barrel cleared"] call CBA_fnc_notify;
}, {}, "Clearing frozen condensate...", {currentWeapon (_this select 0 select 0) == (_this select 0 select 1)}] call ace_common_fnc_progressBar;
