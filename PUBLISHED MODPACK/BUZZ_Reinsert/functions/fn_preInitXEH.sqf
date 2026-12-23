// Entries are [unit, terminal]. Only the server changes the list.
if (isNil "BUZZ_Reinsert_queue") then { BUZZ_Reinsert_queue = [] };

private _category = "BUZZ Reinsert Terminal";

// ---- Client settings ----
["BUZZ_Reinsert_enabled", "CHECKBOX",
	["Show reinsert display", "Show who is waiting for a reinsert while you are piloting a LAAT/i."],
	_category, true, 0
] call CBA_fnc_addSetting;

["BUZZ_Reinsert_scale", "SLIDER",
	["Display size", "Move the display in Options > Game > Layout."],
	_category, [0.6, 1.8, 1, 2], 0
] call CBA_fnc_addSetting;

["BUZZ_Reinsert_opacity", "SLIDER",
	["Display opacity", "How solid the display looks."],
	_category, [0.2, 1, 0.9, 2], 0
] call CBA_fnc_addSetting;

["BUZZ_Reinsert_brightness", "SLIDER",
	["Helmet brightness", "Light on the 3D helmets."],
	_category, [0.1, 5, 1, 2], 0
] call CBA_fnc_addSetting;

["BUZZ_Reinsert_preview", "CHECKBOX",
	["Preview display", "Show the display even when you are not flying, with your own helmet if nobody is waiting. Use it to check the position, size and brightness."],
	_category, false, 0
] call CBA_fnc_addSetting;

["BUZZ_Reinsert_sound", "CHECKBOX",
	["Sound on new request", "Play a sound when another trooper requests a reinsert."],
	_category, true, 0
] call CBA_fnc_addSetting;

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
	if (hasInterface) then { [{ call BUZZ_Reinsert_fnc_hudTick }, 0.5] call CBA_fnc_addPerFrameHandler };
}] call CBA_fnc_addEventHandler;
