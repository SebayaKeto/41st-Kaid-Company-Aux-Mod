private _unit = call CBA_fnc_currentUnit;
private _units = [];
// Arma cannot run a Picture-in-Picture camera next to Zeus, Arsenal or spectator: it blocks their controls.
private _zeusOpen = !isNull findDisplay 312;
private _otherCamera = _zeusOpen
	|| { missionNamespace getVariable ["BUZZ_Reinsert_zeusRestarting", false] }
	|| { (call CBA_fnc_getActiveFeatureCamera) isNotEqualTo "" };
if (
	BUZZ_Reinsert_enabled
	&& { !_otherCamera }
	&& { !(missionNamespace getVariable ["BUZZ_Reinsert_hidden", false]) }
	&& { BUZZ_Reinsert_preview || { [_unit] call BUZZ_Reinsert_fnc_isPilot } }
) then {
	_units = (BUZZ_Reinsert_queue apply { _x select 0 }) select { alive _x };
};

if (BUZZ_Reinsert_preview && { !_otherCamera } && { _units isEqualTo [] } && { alive _unit }) then { _units = [_unit] };

private _display = uiNamespace getVariable ["BUZZ_Reinsert_display", displayNull];
if (_units isEqualTo []) exitWith {
	if (!isNull _display) then { "BUZZ_Reinsert" cutFadeOut 0 };
	private _zeusBlocked = _zeusOpen && { !isNull (missionNamespace getVariable ["BUZZ_Reinsert_stageCamera", objNull]) };
	call BUZZ_Reinsert_fnc_stageClear;
	if (_zeusBlocked) then { call BUZZ_Reinsert_fnc_restartZeus };
	// Remember who was listed, so leaving Zeus only plays the chime for new requests.
	if (!_otherCamera) then { BUZZ_Reinsert_shown = [] };
	BUZZ_Reinsert_drawn = [];
};

// Position from the player's layout, or the default from config.
private _default = (getArray (configFile >> "CfgUIGrids" >> "IGUI" >> "Presets" >> "Arma3" >> "Variables" >> "BUZZ_Reinsert_hud")) select 0;
private _left = profileNamespace getVariable ["IGUI_BUZZ_Reinsert_hud_X", call compile (_default select 0)];
private _top = profileNamespace getVariable ["IGUI_BUZZ_Reinsert_hud_Y", call compile (_default select 1)];

// Start the 3D stage again when the Picture-in-Picture or resolution settings change.
private _videoOptions = getVideoOptions;
private _video = str [isPiPEnabled, getResolution, _videoOptions get "pipQuality", _videoOptions get "pipVisibility"];
if (_video isNotEqualTo (missionNamespace getVariable ["BUZZ_Reinsert_video", ""])) then {
	BUZZ_Reinsert_video = _video;
	BUZZ_Reinsert_drawn = [];
	call BUZZ_Reinsert_fnc_stageClear;
};

// There is no sun on the 3D helmets at night, so they light up by themselves until it is fully day.
private _glow = if (sunOrMoon < 1) then { round BUZZ_Reinsert_nightBrightness } else { 0 };

// Redraw only when something on the display has changed.
private _drawing = [
	_units apply { [name _x, headgear _x, groupId group _x] },
	_left, _top, BUZZ_Reinsert_scale, BUZZ_Reinsert_opacity,
	BUZZ_Reinsert_showHelmets, BUZZ_Reinsert_showNames, BUZZ_Reinsert_showSquads, BUZZ_Reinsert_showBreakdown,
	_glow
];
if (isNull _display || { _drawing isNotEqualTo (missionNamespace getVariable ["BUZZ_Reinsert_drawn", []]) }) then {
	BUZZ_Reinsert_drawn = _drawing;
	[_drawing select 0, _left, _top, _glow] call BUZZ_Reinsert_fnc_hudDraw;
};

call BUZZ_Reinsert_fnc_stageRefresh;

if (BUZZ_Reinsert_sound && { (_units - [_unit] - (missionNamespace getVariable ["BUZZ_Reinsert_shown", []])) isNotEqualTo [] }) then {
	playSoundUI ["BUZZ_Reinsert_Chime", BUZZ_Reinsert_volume];
};
BUZZ_Reinsert_shown = _units;
