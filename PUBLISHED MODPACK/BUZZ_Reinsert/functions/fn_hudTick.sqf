private _unit = call CBA_fnc_currentUnit;
private _units = [];
if (
	BUZZ_Reinsert_enabled
	&& { !(missionNamespace getVariable ["BUZZ_Reinsert_hidden", false]) }
	&& { BUZZ_Reinsert_preview || { [_unit] call BUZZ_Reinsert_fnc_isPilot } }
) then {
	_units = (BUZZ_Reinsert_queue apply { _x select 0 }) select { alive _x };
};

if (BUZZ_Reinsert_preview && { _units isEqualTo [] } && { alive _unit }) then { _units = [_unit] };

private _display = uiNamespace getVariable ["BUZZ_Reinsert_display", displayNull];
if (_units isEqualTo []) exitWith {
	if (!isNull _display) then { "BUZZ_Reinsert" cutFadeOut 0 };
	call BUZZ_Reinsert_fnc_stageClear;
	BUZZ_Reinsert_shown = [];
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

// Redraw only when something on the display has changed.
private _drawing = [_units apply { [name _x, headgear _x] }, _left, _top, BUZZ_Reinsert_scale, BUZZ_Reinsert_opacity];
if (isNull _display || { _drawing isNotEqualTo (missionNamespace getVariable ["BUZZ_Reinsert_drawn", []]) }) then {
	BUZZ_Reinsert_drawn = _drawing;
	[_drawing select 0, _left, _top] call BUZZ_Reinsert_fnc_hudDraw;
};

call BUZZ_Reinsert_fnc_stageRefresh;

if (BUZZ_Reinsert_sound && { (_units - [_unit] - (missionNamespace getVariable ["BUZZ_Reinsert_shown", []])) isNotEqualTo [] }) then {
	playSound "FD_CP_Clear_F";
};
BUZZ_Reinsert_shown = _units;
