params [["_token", "", [""]], ["_unit", objNull, [objNull]]];
if (!isServer || { isNull _unit } || { isNil "BUZZ_Christmas_pending" } || { !(_token in BUZZ_Christmas_pending) }) exitWith {};

(BUZZ_Christmas_pending deleteAt _token) params ["_crate", "_crateId", "_entry", "_uid"];
if (!isNull _crate) then { deleteVehicle _crate };
["BUZZ_Christmas_give", [_entry], _unit] call CBA_fnc_targetEvent;

// ---- Announce ----
_entry params ["_class", "", "_amount", "_rarity", "_itemName"];
private _root = configFile >> "CfgBUZZChristmas";
private _rarityConfig = _root >> "Rarities" >> _rarity;
diag_log format ["[BUZZ_Christmas] %1 (%2) got %3x %4 from %5", name _unit, _uid, _amount, _class, _crateId];
if (getNumber (_rarityConfig >> "announce") == 1) then {
	["BUZZ_Christmas_announce", [name _unit, _itemName, getText (_rarityConfig >> "displayName"), getText (_root >> "Crates" >> _crateId >> "displayName")]] call CBA_fnc_globalEvent;
};
