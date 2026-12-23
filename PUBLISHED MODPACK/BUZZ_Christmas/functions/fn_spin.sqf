#define CARD_COUNT 50
#define WINNER_INDEX 43
#define SPIN_TIME 7.5

params ["_crate", "_entry", "_token"];
if (_token isEqualTo (missionNamespace getVariable ["BUZZ_Christmas_token", ""])) exitWith {};
private _display = findDisplay 41225;
if (
	isNull _display
	|| { (_display getVariable ["BUZZ_Christmas_object", objNull]) isNotEqualTo _crate }
	|| { !((_display getVariable ["BUZZ_Christmas_state", "idle"]) in ["idle", "waiting"]) }
) exitWith {
	["BUZZ_Christmas_release", [_token]] call CBA_fnc_serverEvent;
};

_display setVariable ["BUZZ_Christmas_state", "spinning"];
missionNamespace setVariable ["BUZZ_Christmas_token", _token];
(_display displayCtrl 105) ctrlEnable false;
(_display displayCtrl 106) ctrlEnable false;

[_display] call BUZZ_Christmas_fnc_stopEffects;
missionNamespace setVariable ["BUZZ_Christmas_music", playSound "BUZZ_Christmas_Start"];

// ---- Build Strip ----
private _unit = safeZoneH min (safeZoneW / 1.3);
private _reelW = 1.10 * _unit;
private _cardW = 0.22 * _unit;
private _loot = _display getVariable ["BUZZ_Christmas_loot", []];
ctrlDelete (_display getVariable ["BUZZ_Christmas_strip", controlNull]);

private _strip = _display ctrlCreate ["BUZZ_Christmas_RscGroup", -1, _display displayCtrl 101];
_strip ctrlSetPosition [0, 0, CARD_COUNT * _cardW, _cardW];
_strip ctrlCommit 0;
_display setVariable ["BUZZ_Christmas_strip", _strip];
for "_i" from 0 to (CARD_COUNT - 1) do {
	private _card = if (_i == WINNER_INDEX || { _loot isEqualTo [] }) then { _entry } else { [_loot] call BUZZ_Christmas_fnc_roll };
	[_display, _strip, _card, _i * _cardW, 0, _cardW, _cardW] call BUZZ_Christmas_fnc_makeCard;
};

// ---- Animate ----
private _distance = (WINNER_INDEX + 0.5 + (random 0.8) - 0.4) * _cardW - _reelW / 2;
[
	BUZZ_Christmas_fnc_spinFrame,
	0,
	[_display, _strip, _distance, _cardW, _reelW, diag_tickTime, SPIN_TIME, [-1, 0]]
] call CBA_fnc_addPerFrameHandler;
