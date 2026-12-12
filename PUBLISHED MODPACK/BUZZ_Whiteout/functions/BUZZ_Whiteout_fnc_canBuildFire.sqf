// Can build fire
params ["_unit", ["_needItem", true]];
if (!alive _unit || {!isNull objectParent _unit} || {surfaceIsWater getPosASL _unit && {((getPosASL _unit) select 2) < 0.5}}) exitWith {false};
private _item = missionNamespace getVariable ["BUZZ_Whiteout_fireItem", ""];
if (_needItem && {_item != ""} && {!(_item in (items _unit))}) exitWith {false};
private _eod = if (isNil "ace_common_fnc_isEOD") then {_unit getUnitTrait "explosiveSpecialist"} else {[_unit] call ace_common_fnc_isEOD};
switch (missionNamespace getVariable ["BUZZ_Whiteout_fireWho", 2]) do {
    case 0: {true};
    case 1: {_eod || {_unit getUnitTrait "engineer"} || {!isNil "ace_common_fnc_isEngineer" && {[_unit] call ace_common_fnc_isEngineer}}};
    default {_eod};
}
