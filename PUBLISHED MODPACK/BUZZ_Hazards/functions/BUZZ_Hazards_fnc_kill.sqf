// Hazard kill
params ["_unit", ["_cause", "Hazard exposure"]];
if (!alive _unit) exitWith {};
// Protected units
if (!isDamageAllowed _unit) exitWith {};
if (!isNull (_unit getVariable ["bis_fnc_moduleRemoteControl_owner", objNull])) exitWith {};
if (hasInterface && {_unit == player} && {!isNull findDisplay 312 || {!isNull (missionNamespace getVariable ["bis_fnc_moduleRemoteControl_unit", objNull])}}) exitWith {};
_unit setVariable ["ace_medical_causeOfDeath", _cause, true];
_unit setDamage 1;
