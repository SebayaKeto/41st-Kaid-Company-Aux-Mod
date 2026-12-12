/*
    FST_fnc_serverSpawnVehicle
    Server only. Handler for the CBA server event "FST_VS_spawn" sent by FST_fnc_spawnVehicle.
    params ["_className", "_posASL", "_dir", "_storeKey", "_owner", "_displayName", "_padName"]
    Reports the result back to the requesting client with the "FST_VS_status" event.
*/
params ["_className", "_posASL", "_dir", "_storeKey", ["_owner", 0], ["_displayName", ""], ["_padName", ""]];
if (!isServer) exitWith {};

private _reply = {
    params ["_text", "_color"];
    if (_owner > 0) then { ["FST_VS_status", [_text, _color], _owner] call CBA_fnc_ownerEvent; };
};

if !(isClass (configFile >> "CfgVehicles" >> _className)) exitWith {
    [format ["> DEPLOY FAILED: %1 IS NOT LOADED ON THE SERVER.", _className], [0.95, 0.30, 0.30, 1.0]] call _reply;
    diag_log format ["[FST_VehicleSpawner] Spawn failed, class not on server: %1", _className];
};

private _vehicle = createVehicle [_className, ASLToATL _posASL, [], 0, "CAN_COLLIDE"];
if (isNull _vehicle) exitWith {
    [format ["> DEPLOY FAILED: COULD NOT CREATE %1.", _className], [0.95, 0.30, 0.30, 1.0]] call _reply;
    diag_log format ["[FST_VehicleSpawner] createVehicle returned null: %1", _className];
};
_vehicle setDir _dir;
_vehicle setPosASL _posASL;
_vehicle setVelocity [0, 0, 0];
_vehicle setVariable ["FST_VS_spawned", true, true];
missionNamespace setVariable [_storeKey, _vehicle, true];

[format ["> DEPLOYED: %1 ON %2.", _displayName, _padName], [0.20, 0.90, 0.30, 1.0]] call _reply;
