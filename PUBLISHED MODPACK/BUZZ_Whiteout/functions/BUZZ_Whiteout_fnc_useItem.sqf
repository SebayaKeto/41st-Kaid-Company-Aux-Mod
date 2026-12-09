// Use item
params ["_player", "_item", "_key", "_time", "_title"];
[_time, [_player, _item, _key], {
    (_this select 0) params ["_player", "_item", "_key"];
    if !(_item in (items _player)) exitWith {};
    _player removeItem _item;
    [_player, "cold", _key, _player] call BUZZ_Hazards_fnc_treat;
}, {}, _title, {(_this select 0 select 1) in (items (_this select 0 select 0))}] call ace_common_fnc_progressBar;
