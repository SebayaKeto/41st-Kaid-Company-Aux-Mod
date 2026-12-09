// Fast tick
if (isNull player) exitWith {};
private _ws = weaponState player;
private _reloading = count _ws > 6 && {(_ws select 6) > 0};
[player, _reloading] call BUZZ_Whiteout_fnc_applySpeed;
