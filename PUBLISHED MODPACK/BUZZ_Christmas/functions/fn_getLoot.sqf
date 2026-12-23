params [["_crateId", "", [""]]];

private _cache = uiNamespace getVariable "BUZZ_Christmas_lootCache";
if (isNil "_cache") then {
	_cache = createHashMap;
	uiNamespace setVariable ["BUZZ_Christmas_lootCache", _cache];
};
if (_crateId in _cache) exitWith { _cache get _crateId };

private _root = configFile >> "CfgBUZZChristmas";
private _loot = [];
{
	private _class = configName _x;
	private _rarity = getText (_x >> "rarity");
	private _kind = "";
	private _itemConfig = configNull;

	// ---- Item Type ----
	{
		_x params ["_root", "_defaultKind"];
		private _candidate = configFile >> _root >> _class;
		if (isClass _candidate) exitWith {
			_itemConfig = _candidate;
			_kind = _defaultKind;
			if (_root isEqualTo "CfgWeapons" && { getNumber (_candidate >> "type") in [1, 2, 4] }) then { _kind = "weapon" };
			if (_root isEqualTo "CfgVehicles" && { getNumber (_candidate >> "isBackpack") != 1 }) then { _kind = "" };
		};
	} forEach [["CfgMagazines", "magazine"], ["CfgWeapons", "item"], ["CfgGlasses", "item"], ["CfgVehicles", "backpack"]];

	// ---- Spare Ammo ----
	private _name = getText (_itemConfig >> "displayName");
	if (_class == "BUZZ_SpareAmmo") then {
		_kind = "ammo";
		_name = "Spare Ammo";
		_itemConfig = configFile >> "CfgMagazines" >> getText (configFile >> "CfgBUZZChristmasAmmo" >> "fallback");
	};

	// ---- Entry ----
	if (_kind isEqualTo "" || { !isClass (_root >> "Rarities" >> _rarity) }) then {
		diag_log format ["[BUZZ_Christmas] Skipped '%1' in crate '%2': missing item, unsupported type or unknown rarity '%3'", _class, _crateId, _rarity];
	} else {
		_loot pushBack [
			_class,
			_kind,
			1 max getNumber (_x >> "amount"),
			_rarity,
			_name,
			getText (_itemConfig >> "picture")
		];
	};
} forEach ("true" configClasses (_root >> "Crates" >> _crateId >> "Items"));

_cache set [_crateId, _loot];
_loot
