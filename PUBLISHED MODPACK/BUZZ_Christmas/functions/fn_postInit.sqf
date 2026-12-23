// ---- Server ----
if (isServer) then {
	["BUZZ_Christmas_open", { _this call BUZZ_Christmas_fnc_serverOpen }] call CBA_fnc_addEventHandler;
	["BUZZ_Christmas_claim", { _this call BUZZ_Christmas_fnc_serverClaim }] call CBA_fnc_addEventHandler;
	["BUZZ_Christmas_release", { _this call BUZZ_Christmas_fnc_serverRelease }] call CBA_fnc_addEventHandler;
	addMissionEventHandler ["PlayerDisconnected", {
		params ["", "_uid"];
		if (isNil "BUZZ_Christmas_pending") exitWith {};
		private _tokens = keys BUZZ_Christmas_pending select { ((BUZZ_Christmas_pending get _x) select 3) isEqualTo _uid };
		{ [_x] call BUZZ_Christmas_fnc_serverRelease } forEach _tokens;
	}];
};

// ---- Client ----
if (!hasInterface) exitWith {};

["BUZZ_Christmas_spin", { _this call BUZZ_Christmas_fnc_spin }] call CBA_fnc_addEventHandler;
["BUZZ_Christmas_give", { _this call BUZZ_Christmas_fnc_give }] call CBA_fnc_addEventHandler;

["BUZZ_Christmas_denied", {
	params ["_crate", "_message"];
	private _display = findDisplay 41225;
	if (isNull _display || { (_display getVariable ["BUZZ_Christmas_state", "idle"]) isNotEqualTo "waiting" }) exitWith {};
	if (!isNull _crate && { (_display getVariable ["BUZZ_Christmas_object", objNull]) isNotEqualTo _crate }) exitWith {};
	_display setVariable ["BUZZ_Christmas_state", "idle"];
	(_display displayCtrl 103) ctrlSetStructuredText parseText format ["<t color='#ff7070'>%1</t>", _message];
}] call CBA_fnc_addEventHandler;

["BUZZ_Christmas_announce", {
	params ["_player", "_item", "_rarity", "_crateName"];
	systemChat format ["%1 opened a %2 and got %3 (%4)!", _player, _crateName, _item, _rarity];
}] call CBA_fnc_addEventHandler;
