params ["_terminal"];
if (_terminal getVariable ["BUZZ_Reinsert_hasActions", false]) exitWith {};
_terminal setVariable ["BUZZ_Reinsert_hasActions", true];

{
	_x params ["_title", "_adding", "_check"];
	_terminal addAction [
		_title,
		{
			params ["_target", "_caller", "", "_adding"];
			[_caller, _adding, _target] call BUZZ_Reinsert_fnc_request;
		},
		_adding, 6, true, true, "",
		"alive _this && { isNull objectParent _this } && " + _check,
		4
	];
} forEach [
	["<t color='#ffcc26'>Request Reinsert</t>", true, "{ !([_this] call BUZZ_Reinsert_fnc_isWaiting) }"],
	["<t color='#ff7070'>Cancel Reinsert Request</t>", false, "{ [_this] call BUZZ_Reinsert_fnc_isWaiting }"]
];
