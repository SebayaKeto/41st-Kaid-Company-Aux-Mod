params ["_crate"];
if (isNull _crate || { !isNull (findDisplay 41225) } || { !createDialog "BUZZ_Christmas_Dialog" }) exitWith {};

private _display = findDisplay 41225;
private _crateId = getText (configOf _crate >> "BUZZ_Christmas_crateId");
private _loot = [_crateId] call BUZZ_Christmas_fnc_getLoot;
_display setVariable ["BUZZ_Christmas_object", _crate];
_display setVariable ["BUZZ_Christmas_loot", _loot];
_display setVariable ["BUZZ_Christmas_state", "idle"];

(_display displayCtrl 100) ctrlSetText toUpper getText (configFile >> "CfgBUZZChristmas" >> "Crates" >> _crateId >> "displayName");
(_display displayCtrl 101) ctrlEnable false;

// ---- Contents ----
private _contents = _display displayCtrl 104;
private _unit = safeZoneH min (safeZoneW / 1.3);
private _cardW = 0.18 * _unit;
private _cardH = 0.145 * _unit;
{
	private _column = _forEachIndex mod 6;
	private _row = floor (_forEachIndex / 6);
	[_display, _contents, _x, _column * _cardW, _row * _cardH, _cardW, _cardH] call BUZZ_Christmas_fnc_makeCard;
} forEach _loot;

// ---- Reel Preview ----
private _reel = _display displayCtrl 101;
if (_loot isNotEqualTo []) then {
	private _strip = _display ctrlCreate ["BUZZ_Christmas_RscGroup", -1, _reel];
	_strip ctrlSetPosition [0, 0, 1.10 * _unit, 0.22 * _unit];
	_strip ctrlCommit 0;
	for "_i" from 0 to 4 do {
		[_display, _strip, _loot select (_i mod count _loot), _i * 0.22 * _unit, 0, 0.22 * _unit, 0.22 * _unit] call BUZZ_Christmas_fnc_makeCard;
	};
	_display setVariable ["BUZZ_Christmas_strip", _strip];
};

// ---- Events ----
(_display displayCtrl 105) ctrlAddEventHandler ["ButtonClick", { [ctrlParent (_this select 0)] call BUZZ_Christmas_fnc_requestOpen }];
(_display displayCtrl 106) ctrlAddEventHandler ["ButtonClick", { (ctrlParent (_this select 0)) closeDisplay 2 }];
_display displayAddEventHandler ["KeyDown", {
	params ["_display", "_key"];
	_key == 1 && { (_display getVariable ["BUZZ_Christmas_state", "idle"]) isEqualTo "spinning" }
}];
_display displayAddEventHandler ["Unload", {
	params ["_display"];
	[_display] call BUZZ_Christmas_fnc_stopEffects;
	call BUZZ_Christmas_fnc_claim;
}];
