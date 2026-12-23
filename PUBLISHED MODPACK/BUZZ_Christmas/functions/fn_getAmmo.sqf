params ["_unit"];

private _root = configFile >> "CfgBUZZChristmasAmmo";
private _fallback = getText (_root >> "fallback");
private _weapon = primaryWeapon _unit;
if (_weapon isEqualTo "") exitWith { _fallback };

// ---- Kit Menu Ammo ----
private _compatible = [_weapon] call CBA_fnc_compatibleMagazines;
private _isCompatible = { params ["_magazine"]; _compatible findIf { _x == _magazine } > -1 };
private _ammo = "";
private _config = configFile >> "CfgWeapons" >> _weapon;
while { !isNull _config && { _ammo isEqualTo "" } } do {
	private _candidate = getText (_root >> "Weapons" >> configName _config);
	if (_candidate isNotEqualTo "" && { [_candidate] call _isCompatible }) then { _ammo = _candidate };
	_config = inheritsFrom _config;
};
if (_ammo isNotEqualTo "") exitWith { _ammo };

// ---- Other Weapons ----
private _loaded = primaryWeaponMagazine _unit;
private _index = _loaded findIf { [_x] call _isCompatible };
if (_index > -1) exitWith { _loaded select _index };
_compatible param [0, _fallback]
