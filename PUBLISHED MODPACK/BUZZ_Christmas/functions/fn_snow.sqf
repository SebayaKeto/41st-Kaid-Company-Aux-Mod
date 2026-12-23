#define FLAKE_COUNT 80

params ["_display"];

// ---- Create Flakes ----
private _unit = safeZoneH min (safeZoneW / 1.3);
private _flakes = [];
for "_i" from 1 to FLAKE_COUNT do {
	private _size = (0.010 + random 0.022) * _unit;
	private _flake = _display ctrlCreate ["BUZZ_Christmas_RscPicture", -1];
	_flake ctrlSetText "\BUZZ_Christmas\data\snowflake_ca.paa";
	_flake ctrlSetTextColor [1, 1, 1, 0.45 + random 0.5];
	_flake ctrlEnable false;
	private _x = safeZoneX + random safeZoneW;
	private _y = safeZoneY - _size - random (safeZoneH * 0.9);
	_flake ctrlSetPosition [_x, _y, _size * 0.75, _size];
	_flake ctrlCommit 0;
	_flakes pushBack [_flake, _x, _y, (0.10 + random 0.14) * safeZoneH, (0.005 + random 0.02) * _unit, random 360, _size];
};
_display setVariable ["BUZZ_Christmas_flakes", _flakes];

// ---- Animate ----
[{
	params ["_args", "_handle"];
	_args params ["_display", "_flakes"];
	if (isNull _display || { _flakes isEqualTo [] }) exitWith { [_handle] call CBA_fnc_removePerFrameHandler };
	{
		_x params ["_flake", "_baseX", "_y", "_speed", "_sway", "_phase", "_size"];
		_y = _y + _speed * diag_deltaTime;
		if (_y > safeZoneY + safeZoneH) then { _y = safeZoneY - _size };
		_x set [2, _y];
		_flake ctrlSetPositionX (_baseX + _sway * sin (_phase + diag_tickTime * 60));
		_flake ctrlSetPositionY _y;
		_flake ctrlCommit 0;
	} forEach _flakes;
}, 0, [_display, _flakes]] call CBA_fnc_addPerFrameHandler;
