params ["_display"];
if ((_display getVariable ["BUZZ_Christmas_state", "idle"]) isNotEqualTo "idle") exitWith {};

private _crate = _display getVariable ["BUZZ_Christmas_object", objNull];
if (isNull _crate) exitWith {
	(_display displayCtrl 103) ctrlSetStructuredText parseText "<t color='#ff7070'>This present has already been opened.</t>";
};
_display setVariable ["BUZZ_Christmas_state", "waiting"];
(_display displayCtrl 103) ctrlSetStructuredText parseText "";
["BUZZ_Christmas_open", [_crate, player]] call CBA_fnc_serverEvent;

// ---- Timeout ----
[{
	params ["_display"];
	if (isNull _display || { (_display getVariable ["BUZZ_Christmas_state", "idle"]) isNotEqualTo "waiting" }) exitWith {};
	_display setVariable ["BUZZ_Christmas_state", "idle"];
	(_display displayCtrl 103) ctrlSetStructuredText parseText "<t color='#ff7070'>No answer from the server. Try again.</t>";
}, [_display], 5] call CBA_fnc_waitAndExecute;
