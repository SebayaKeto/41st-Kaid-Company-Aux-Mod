params [["_crate", objNull, [objNull]]];
if (isNull _crate || { !isNil { _crate getVariable "BUZZ_Christmas_crateId" } }) exitWith {};

private _crateId = configName (configFile >> "CfgBUZZChristmas" >> "Crates" >> typeOf _crate);
if (_crateId isEqualTo "") exitWith {};
_crate setVariable ["BUZZ_Christmas_crateId", _crateId, true];
private _jipId = ["BUZZ_Christmas_setup", [_crate, _crateId]] call CBA_fnc_globalEventJIP;
[_jipId, _crate] call CBA_fnc_removeGlobalEventJIP;
