// Opens the arsenal at a locker. ACE arsenal if ACE is loaded, otherwise the standard one.
params ["_locker"];
if (isNil "ace_arsenal_fnc_openBox") exitWith {
	["Open", [true]] call BIS_fnc_arsenal;
};
// A locker that a mission maker filled with ACE arsenal items only offers those items
private _full = isNil {_locker getVariable "ace_arsenal_virtualItems"};
[_locker, player, _full] call ace_arsenal_fnc_openBox;
