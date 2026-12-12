// Put out fire
params ["_fire"];
if (isNull _fire) exitWith {};
_fire setVariable ["BUZZ_Whiteout_campfire", false, true];
_fire inflame false;
[{deleteVehicle _this}, _fire, 2] call CBA_fnc_waitAndExecute;
