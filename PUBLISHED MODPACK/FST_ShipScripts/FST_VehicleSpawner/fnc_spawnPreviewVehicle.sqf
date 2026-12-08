/*
    FST_fnc_spawnPreviewVehicle
*/
if (!hasInterface) exitWith {};
call FST_fnc_removePreviewVehicle;
private _className = uiNamespace getVariable ["GUI_SelectedClass", ""];
if (_className == "") exitWith {};
private _pad = call FST_fnc_getSelectedPad;
if (isNull _pad) exitWith {};

private _posASL  = [_pad] call FST_fnc_padSpawnPos;
private _preview = _className createVehicleLocal (ASLToATL _posASL);
_preview setDir (((getDir _pad) + (_pad getVariable ["FST_ShipPad_vehRelDir", 0])) % 360);
_preview setPosASL _posASL;
_preview allowDamage false;
_preview enableSimulation false;
{ deleteVehicle _x } forEach crew _preview;

uiNamespace setVariable ["GUI_PreviewVehicle", _preview];
