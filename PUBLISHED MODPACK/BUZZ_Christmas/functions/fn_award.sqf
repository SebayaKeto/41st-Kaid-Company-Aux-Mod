params ["_entry"];
_entry params ["_class", "_kind", "_amount"];
private _unit = player;
private _ammoName = "";
if (_kind isEqualTo "ammo") then {
	_class = [_unit] call BUZZ_Christmas_fnc_getAmmo;
	_kind = "magazine";
	_ammoName = getText (configFile >> "CfgMagazines" >> _class >> "displayName");
};
private _leftOver = 0;

// ---- Give Item ----
private _dropped = false;
for "_i" from 1 to _amount do {
	switch (true) do {
		case (!alive _unit): { _leftOver = _leftOver + 1 };
		case (_kind isEqualTo "backpack"): {
			if (backpack _unit isEqualTo "") then { _unit addBackpackGlobal _class } else { _leftOver = _leftOver + 1 };
		};
		default {
			([_unit, _class] call ace_common_fnc_addToInventory) params ["_added"];
			if (!_added) then { _dropped = true };
		};
	};
};

// ---- Drop Overflow ----
if (_leftOver > 0) then {
	private _holder = createVehicle ["GroundWeaponHolder", getPosATL _unit, [], 0, "CAN_COLLIDE"];
	_holder setPosASL getPosASL _unit;
	switch (_kind) do {
		case "weapon": { _holder addWeaponCargoGlobal [_class, _leftOver] };
		case "backpack": { _holder addBackpackCargoGlobal [_class, _leftOver] };
		case "magazine": { _holder addMagazineCargoGlobal [_class, _leftOver] };
		default { _holder addItemCargoGlobal [_class, _leftOver] };
	};
};

[_dropped || { _leftOver > 0 }, _ammoName]
