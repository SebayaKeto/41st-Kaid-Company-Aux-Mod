// Returns [inventory icon, texture, crop, face, model class] for a helmet class.
// Texture is "" when there is no flat version. Model class is "" when there is no 3D version.
params ["_helmet"];
if (isNil "BUZZ_Reinsert_artCache") then { BUZZ_Reinsert_artCache = createHashMap };
private _cached = BUZZ_Reinsert_artCache get _helmet;
if (!isNil "_cached") exitWith { _cached };

private _weapon = configFile >> "CfgWeapons" >> _helmet;
private _icon = getText (_weapon >> "picture");
if (_helmet isEqualTo "" || { _icon isEqualTo "" }) then {
	_icon = "\A3\ui_f\data\igui\cfg\simpleTasks\types\meet_ca.paa";
};
private _art = [_icon, "", [0, 0, 1, 1], false, ""];

if (_helmet isNotEqualTo "") then {
	private _model = getText (_weapon >> "ItemInfo" >> "uniformModel");
	if (_model isEqualTo "") then { _model = getText (_weapon >> "model") };
	private _file = (_model splitString "\/") param [count (_model splitString "\/") - 1, ""];
	_file = (_file splitString ".") param [0, ""];
	private _names = [_file] + ([_weapon, true] call BIS_fnc_returnParents);

	private _layouts = configFile >> "CfgBUZZReinsert" >> "Helmets";
	private _index = _names findIf { _x isNotEqualTo "" && { isClass (_layouts >> _x) } };
	private _texture = (getArray (_weapon >> "hiddenSelectionsTextures")) param [0, ""];

	private _modelClass = "BUZZ_Reinsert_Model_" + _file;
	if (_texture isNotEqualTo "" && { isClass (configFile >> "CfgVehicles" >> _modelClass) }) then {
		_art set [4, _modelClass];
	};
	if (_index > -1 && { _texture isNotEqualTo "" }) then {
		private _layout = _layouts >> (_names select _index);
		_art = [_icon, _texture, getArray (_layout >> "crop"), getNumber (_layout >> "face") == 1, _art select 4];
	};
};

BUZZ_Reinsert_artCache set [_helmet, _art];
_art
