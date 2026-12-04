/*
	FST_ATAP_fnc_fired
	CBA FiredBIS XEH on FST_ATAP_Base. Runs on every machine.
*/
params ["_vehicle", "_weapon", "_muzzle", "_mode", "_ammo", "_magazine", "_projectile", "_gunner"];

if (_weapon != "FST_ATAP_mortar") exitWith {};
if (isNull _projectile) exitWith {};

// Barrel Alignment Correction
private _v = velocity _projectile;
private _spd = vectorMagnitude _v;
if (_spd > 1) then {
	private _vm = _vehicle vectorWorldToModel _v;
	private _a = (_vm select 0) atan2 (_vm select 1);
	private _e = deg (_vehicle animationSourcePhase "Maingun");
	private _dirWorld = _vehicle vectorModelToWorld [cos _e * sin _a, cos _e * cos _a, sin _e];
	private _we = asin ((_dirWorld select 2) max -1 min 1);
	private _wa = (_v select 0) atan2 (_v select 1);
	_projectile setVelocity ([cos _we * sin _wa, cos _we * cos _wa, sin _we] vectorMultiply _spd);
};

// Smoke / Illumination Airburst
private _burstHeight = getNumber (configFile >> "CfgAmmo" >> _ammo >> "FST_burstHeight");
if (_burstHeight > 0) then {
	addMissionEventHandler ["EachFrame", {
		_thisArgs params ["_p", "_h"];
		if (isNull _p) exitWith { removeMissionEventHandler ["EachFrame", _thisEventHandler] };
		private _pos = getPosASL _p;
		if ((velocity _p) select 2 < 0 && {(_pos select 2) - (getTerrainHeightASL _pos) < _h}) then {
			triggerAmmo _p;
			removeMissionEventHandler ["EachFrame", _thisEventHandler];
		};
	}, [_projectile, _burstHeight]];
};
