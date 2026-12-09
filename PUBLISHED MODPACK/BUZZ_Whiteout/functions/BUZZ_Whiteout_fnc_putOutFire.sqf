// Put out fire
params ["_fire"];
if (isNull _fire) exitWith {};
_fire inflame false;
[{deleteVehicle _this}, _fire, 2] call CBA_fnc_waitAndExecute;
