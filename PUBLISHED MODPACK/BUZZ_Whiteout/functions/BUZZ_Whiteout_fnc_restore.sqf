// Restore
params ["_unit"];
if ((_unit getVariable ["BUZZ_WO_animCoef", 1]) != 1) then {
    _unit setVariable ["BUZZ_WO_animCoef", nil];
    [_unit, 1] remoteExecCall ["setAnimSpeedCoef", 0];
};
[_unit, false] call BUZZ_Whiteout_fnc_blizzardSkills;
if (_unit getVariable ["BUZZ_Whiteout_inCold", false]) then {_unit setVariable ["BUZZ_Whiteout_inCold", false, true]};
[_unit, "", true] call BUZZ_Whiteout_fnc_thawWeapon;
