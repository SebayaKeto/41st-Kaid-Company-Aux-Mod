private _camera = missionNamespace getVariable ["BUZZ_Reinsert_stageCamera", objNull];
if (isNull _camera) exitWith {};

_camera cameraEffect ["terminate", "back", "buzz_reinsert_pip"];
camDestroy _camera;
{ deleteVehicle _x } forEach (BUZZ_Reinsert_stageHelmets + BUZZ_Reinsert_stageBackdrop + [BUZZ_Reinsert_stageLight]);
BUZZ_Reinsert_stageHelmets = [];
BUZZ_Reinsert_stageBackdrop = [];
