if (isNull (missionNamespace getVariable ["BUZZ_Reinsert_stageCamera", objNull])) exitWith {};

// Closing a cTab helmet camera or a CBA scope stops every Picture-in-Picture camera, so restart ours.
BUZZ_Reinsert_stageCamera cameraEffect ["internal", "back", "buzz_reinsert_pip"];
"buzz_reinsert_pip" setPiPEffect [0];

BUZZ_Reinsert_stageView params ["_fov", "_position"];
BUZZ_Reinsert_stageCamera camSetFov _fov;
BUZZ_Reinsert_stageCamera camCommit 0;
BUZZ_Reinsert_stageCamera setPosWorld _position;
BUZZ_Reinsert_stageCamera setVectorDirAndUp [[0, 1, 0], [0, 0, 1]];
