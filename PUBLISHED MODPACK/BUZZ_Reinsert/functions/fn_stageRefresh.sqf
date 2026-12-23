if (isNull (missionNamespace getVariable ["BUZZ_Reinsert_stageCamera", objNull])) exitWith {};

// Closing a cTab helmet camera or a CBA scope stops every Picture-in-Picture camera, so restart ours.
BUZZ_Reinsert_stageCamera cameraEffect ["internal", "back", "buzz_reinsert_pip"];

// Changing video settings resets the zoom, so set it again.
BUZZ_Reinsert_stageView params ["_fov", "_position"];
BUZZ_Reinsert_stageCamera camSetFov _fov;
BUZZ_Reinsert_stageCamera camCommit 0;
BUZZ_Reinsert_stageCamera setPosWorld _position;
BUZZ_Reinsert_stageCamera setVectorDirAndUp [[0, 1, 0], [0, 0, 1]];

// Daylight needs a much stronger lamp than night for the helmets to look the same.
BUZZ_Reinsert_stageLight setLightBrightness (BUZZ_Reinsert_brightness * linearConversion [0, 1, sunOrMoon, 0.5, 5, true]);
