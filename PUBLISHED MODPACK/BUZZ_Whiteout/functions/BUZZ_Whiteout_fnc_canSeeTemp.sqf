
// Can see temperature
params ["_unit"];
private _who = missionNamespace getVariable ["BUZZ_Whiteout_exactTemp", 1];
if (_who == 0) exitWith {true};
// Medic level
private _trait = _unit getUnitTrait "medic" || {getNumber (configOf _unit >> "attendant") > 0};
(_unit getVariable ["ace_medical_medicClass", [0, 1] select _trait]) >= _who
