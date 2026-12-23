params ["_entry"];
_entry params ["", "", "_amount", "_rarity", "_name"];
([_entry] call BUZZ_Christmas_fnc_award) params ["_dropped", "_ammoName"];
if (_ammoName isNotEqualTo "") then { _name = format ["%1: %2", _name, _ammoName] };

// ---- Result ----
private _display = findDisplay 41225;
if (isNull _display || { (_display getVariable ["BUZZ_Christmas_state", "idle"]) isNotEqualTo "claiming" }) exitWith {
	[["Present opened:<br/>%1%2", _name, ["", format [" x%1", _amount]] select (_amount > 1)], 2.5] call ace_common_fnc_displayTextStructured;
};
private _rarityConfig = configFile >> "CfgBUZZChristmas" >> "Rarities" >> _rarity;
(_display displayCtrl 103) ctrlSetStructuredText parseText format [
	"<t size='1.2' color='%1'>%2%3</t><br/><t size='0.8' color='#e6ebe8'>%4 - %5</t>",
	(getArray (_rarityConfig >> "color")) call BIS_fnc_colorRGBAtoHTML,
	_name,
	["", format [" x%1", _amount]] select (_amount > 1),
	getText (_rarityConfig >> "displayName"),
	["added to your kit", "no room in your kit, dropped at your feet"] select _dropped
];
_display setVariable ["BUZZ_Christmas_state", "done"];
(_display displayCtrl 106) ctrlEnable true;

// ---- Effects ----
private _sound = ["BUZZ_Christmas_Win", "BUZZ_Christmas_WinBig"] select (getNumber (_rarityConfig >> "announce") == 1);
missionNamespace setVariable ["BUZZ_Christmas_music", playSound _sound];
[_display] call BUZZ_Christmas_fnc_snow;
