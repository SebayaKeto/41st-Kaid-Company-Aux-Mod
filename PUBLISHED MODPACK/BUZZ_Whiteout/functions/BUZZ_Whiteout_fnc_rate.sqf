// Cold rate
params ["_unit", "_def", "_rate"];
if (_unit getVariable ["BUZZ_Whiteout_warm", false]) exitWith {0};
private _m = 1;
if (CBA_missionTime < (_unit getVariable ["BUZZ_Whiteout_wetUntil", -1])) then {
    _m = _m * (missionNamespace getVariable ["BUZZ_Whiteout_wetMultiplier", 2]);
};
private _rainK = missionNamespace getVariable ["BUZZ_Whiteout_rainEffect", 1];
if (_rainK > 0 && {rain > 0.05} && {isNull objectParent _unit} && {
    // Open sky
    (lineIntersectsSurfaces [getPosASL _unit vectorAdd [0, 0, 2], getPosASL _unit vectorAdd [0, 0, 30], _unit, objNull, true, 1]) isEqualTo []
}) then {
    _m = _m * (1 + rain * _rainK);
};
if (sunOrMoon < 0.5) then {_m = _m * (missionNamespace getVariable ["BUZZ_Whiteout_nightMultiplier", 1.25])};
_rate * _m
