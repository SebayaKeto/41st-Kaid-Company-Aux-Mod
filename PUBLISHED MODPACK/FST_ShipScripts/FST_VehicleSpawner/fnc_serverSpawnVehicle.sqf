/*
    FST_fnc_serverSpawnVehicle
    Runs on the server only, via remoteExec target 2 from FST_fnc_spawnVehicle.
    params ["_className", "_posASL", "_dir", "_storeKey"]
*/
params ["_className", "_posASL", "_dir", "_storeKey"];
if (!isServer) exitWith {};
private _vehicle = createVehicle [_className, ASLToATL _posASL, [], 0, "CAN_COLLIDE"];
_vehicle setDir _dir;
_vehicle setPosASL _posASL;
_vehicle setVelocity [0, 0, 0];
_vehicle setVariable ["FST_VS_spawned", true, true];
missionNamespace setVariable [_storeKey, _vehicle, true];
