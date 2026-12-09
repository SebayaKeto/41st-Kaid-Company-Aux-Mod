// Blizzard skills
params ["_unit", "_on"];
private _keys = ["spotDistance", "spotTime", "aimingAccuracy", "aimingShake", "aimingSpeed"];
private _orig = _unit getVariable "BUZZ_WO_skillOrig";
if (_on) then {
    if (isNil "_orig") then {
        _orig = _keys apply {_unit skill _x};
        _unit setVariable ["BUZZ_WO_skillOrig", _orig];
        private _aim = [missionNamespace getVariable ["BUZZ_Blizzard_aiAim", 0.2], 1] select ([_unit] call BUZZ_Whiteout_fnc_isBX);
        {
            private _mult = [0.1, 0.5, _aim, _aim, _aim] select _forEachIndex;
            _unit setSkill [_x, (_orig select _forEachIndex) * _mult];
        } forEach _keys;
    };
} else {
    if (!isNil "_orig") then {
        {_unit setSkill [_x, _orig select _forEachIndex]} forEach _keys;
        _unit setVariable ["BUZZ_WO_skillOrig", nil];
    };
};
