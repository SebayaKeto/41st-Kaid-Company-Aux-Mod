// Collapse
params ["_unit", "_def", "_dt"];
if (_unit getVariable ["ACE_isUnconscious", false]) exitWith {};
if (!isNil "ace_medical_fnc_setUnconscious") then {
    [_unit, true, 30 + random 30, true] call ace_medical_fnc_setUnconscious;
} else {
    _unit setUnconscious true;
    [{if (!isNull _this) then {_this setUnconscious false}}, _unit, 30 + random 30] call CBA_fnc_waitAndExecute;
};
