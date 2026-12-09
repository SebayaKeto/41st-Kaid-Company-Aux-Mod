// Rub hands
params ["_player"];
private _V = {missionNamespace getVariable _this};
private _now = CBA_missionTime;
private _until = _player getVariable ["BUZZ_WO_rubCooldown", -1];
if (_now < _until) exitWith {
    [format ["Your hands are numb. Try again in %1 s.", ceil (_until - _now)], 1.5, _player] call ace_common_fnc_displayTextStructured;
};
[2, [_player], {
    (_this select 0) params ["_player"];
    private _V = {missionNamespace getVariable _this};
    private _dose = _player getVariable ["BUZZ_Whiteout_dose", 0];
    [_player, "cold", _dose - (["BUZZ_Whiteout_rubAmount", 2] call _V), -1, false] call BUZZ_Hazards_fnc_setDose;
    private _uses = (_player getVariable ["BUZZ_WO_rubUses", 0]) + 1;
    if (_uses >= (["BUZZ_Whiteout_rubUses", 3] call _V)) then {
        _uses = 0;
        _player setVariable ["BUZZ_WO_rubCooldown", CBA_missionTime + (["BUZZ_Whiteout_rubCooldown", 10] call _V)];
    };
    _player setVariable ["BUZZ_WO_rubUses", _uses];
}, {}, "Rubbing hands..."] call ace_common_fnc_progressBar;
