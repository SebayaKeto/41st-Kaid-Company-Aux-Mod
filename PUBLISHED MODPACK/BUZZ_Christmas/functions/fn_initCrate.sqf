params [["_crate", objNull, [objNull]], ["_crateId", "", [""]]];

private _config = configFile >> "CfgBUZZChristmas" >> "Crates" >> _crateId;
if (isNull _crate || { _crateId isEqualTo "" } || { !isClass _config }) exitWith {
	diag_log format ["[BUZZ_Christmas] Unknown crate '%1' on %2", _crateId, _crate];
};

_crate setVariable ["BUZZ_Christmas_crateId", _crateId];
if (is3DEN || { !hasInterface } || { _crate getVariable ["BUZZ_Christmas_hasAction", false] }) exitWith {};
_crate setVariable ["BUZZ_Christmas_hasAction", true];

_crate addAction [
	format ["<t color='#ffcc26'>Open %1</t>", getText (_config >> "displayName")],
	{
		params ["_target"];
		[_target] call BUZZ_Christmas_fnc_openDialog;
	},
	nil, 6, true, true, "",
	"alive _this && { isNull objectParent _this }",
	4
];
