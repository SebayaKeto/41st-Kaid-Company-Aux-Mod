// Build campfire
params ["_player"];
[missionNamespace getVariable ["BUZZ_Whiteout_fireBuildTime", 10], [_player], {
    (_this select 0) params ["_player"];
    private _item = missionNamespace getVariable ["BUZZ_Whiteout_fireItem", ""];
    if (_item != "" && {!(_item in (items _player))}) exitWith {};
    if (_item != "" && {missionNamespace getVariable ["BUZZ_Whiteout_fireConsume", true]}) then {_player removeItem _item};
    private _pos = _player getPos [1.5, getDir _player];
    private _fire = createVehicle ["Campfire_burning_F", _pos, [], 0, "CAN_COLLIDE"];
    _fire setVariable ["BUZZ_Whiteout_campfire", true, true];
    _fire inflame true;
    ["BUZZ_Whiteout_fireBuilt", [_fire]] call CBA_fnc_serverEvent;
}, {}, "Building campfire...", {[_this select 0 select 0] call BUZZ_Whiteout_fnc_canBuildFire}] call ace_common_fnc_progressBar;
_player playActionNow "Medic";
