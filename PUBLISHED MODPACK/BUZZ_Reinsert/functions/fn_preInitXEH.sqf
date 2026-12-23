// Entries are [unit, terminal]. Only the server changes the list.
if (isNil "BUZZ_Reinsert_queue") then { BUZZ_Reinsert_queue = [] };

private _category = ["41st Aux Addon", "LAAT/i Reinsert"];

// ---- Client settings ----
{
	_x params ["_setting", "_title", "_tooltip", "_default"];
	[_setting, "CHECKBOX", [_title, _tooltip], _category, _default, 0] call CBA_fnc_addSetting;
} forEach [
	["BUZZ_Reinsert_enabled", "Show reinsert display", "Show who is waiting for a reinsert while you are piloting a LAAT/i.", true],
	["BUZZ_Reinsert_showHelmets", "Show helmets", "Show the helmet each waiting trooper is wearing.", true],
	["BUZZ_Reinsert_showNames", "Show names", "Show the name of each waiting trooper.", true],
	["BUZZ_Reinsert_showSquads", "Show squad names", "Show the squad of each waiting trooper under their name.", true],
	["BUZZ_Reinsert_showBreakdown", "Show squad breakdown", "Show how many troopers are waiting from each squad.", true],
	["BUZZ_Reinsert_sound", "Chime on new request", "Play a chime when a trooper is added to the list.", true],
	["BUZZ_Reinsert_preview", "Preview display", "Show the display even when you are not flying, with your own helmet if nobody is waiting. Use it to check the position, size and brightness.", false]
];

{
	_x params ["_setting", "_title", "_tooltip", "_range"];
	[_setting, "SLIDER", [_title, _tooltip], _category, _range, 0] call CBA_fnc_addSetting;
} forEach [
	["BUZZ_Reinsert_volume", "Chime volume", "How loud the chime is.", [0.1, 3, 1, 1]],
	["BUZZ_Reinsert_scale", "Display size", "Move the display in Options > Game > Layout.", [0.6, 1.8, 1, 2]],
	["BUZZ_Reinsert_opacity", "Display opacity", "How solid the display looks.", [0.2, 1, 0.9, 2]],
	["BUZZ_Reinsert_nightBrightness", "Helmet brightness at night", "How brightly the 3D helmets light up when it is dark. Each step is twice as bright as the last.", [1, 12, 6, 0]]
];

// ---- Server setting ----
["BUZZ_Reinsert_clearDistance", "SLIDER",
	["Clear request beyond (m)", "Troopers this far from the terminal they used are taken off the list. 0 turns this off."],
	_category, [0, 2000, 300, 0], 1
] call CBA_fnc_addSetting;

// ---- Keybind ----
if (hasInterface) then {
	[
		["41st Aux Addon", "LAAT/i"], "BUZZ_Reinsert_toggle",
		["Toggle reinsert display", "Hide or show the list of troopers waiting for a reinsert."],
		{
			if !([call CBA_fnc_currentUnit] call BUZZ_Reinsert_fnc_isPilot) exitWith { false };
			BUZZ_Reinsert_hidden = !(missionNamespace getVariable ["BUZZ_Reinsert_hidden", false]);
			call BUZZ_Reinsert_fnc_hudTick;
			true
		},
		{}
	] call CBA_fnc_addKeybind;
};

// ---- Loops ----
["CBA_settingsInitialized", {
	if (isServer) then { [{ call BUZZ_Reinsert_fnc_serverTick }, 2] call CBA_fnc_addPerFrameHandler };
	if (hasInterface) then {
		[{ call BUZZ_Reinsert_fnc_hudTick }, 0.5] call CBA_fnc_addPerFrameHandler;
		// Close the display as soon as Zeus, Arsenal or spectator opens, and bring it back afterwards.
		["featureCamera", { call BUZZ_Reinsert_fnc_hudTick }] call CBA_fnc_addPlayerEventHandler;
	};
}] call CBA_fnc_addEventHandler;
