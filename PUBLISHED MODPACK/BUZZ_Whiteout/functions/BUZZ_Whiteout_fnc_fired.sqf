// Frozen barrel
params ["_unit", "_weapon"];
if (!local _unit || {!isPlayer _unit}) exitWith {};
if !(_weapon in [primaryWeapon _unit, handgunWeapon _unit]) exitWith {};
private _dose = _unit getVariable ["BUZZ_Whiteout_dose", 0];
if (_dose < (missionNamespace getVariable ["BUZZ_Whiteout_jamFrom", 50])) exitWith {};
if (random 100 >= (missionNamespace getVariable ["BUZZ_Whiteout_jamChance", 0.5])) exitWith {};
if !(["cold"] call BUZZ_Hazards_fnc_isOn) exitWith {};
[_unit, _weapon] call BUZZ_Whiteout_fnc_freezeWeapon;
