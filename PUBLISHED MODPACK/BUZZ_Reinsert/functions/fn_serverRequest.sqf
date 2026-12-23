params [["_unit", objNull, [objNull]], ["_adding", true, [true]], ["_terminal", objNull, [objNull]]];
if (isNull _unit || { !alive _unit } || { !isPlayer _unit }) exitWith {};
if (_adding isEqualTo ([_unit] call BUZZ_Reinsert_fnc_isWaiting)) exitWith {};

private _message = "Reinsert request cancelled.";
if (_adding) then {
	BUZZ_Reinsert_queue pushBack [_unit, _terminal];
	private _pilots = { [_x] call BUZZ_Reinsert_fnc_isPilot } count allPlayers;
	_message = if (_pilots > 0) then {
		"Reinsert requested. LAAT/i pilots can see you are waiting."
	} else {
		"Reinsert requested. Nobody is flying a LAAT/i right now, but the next pilot will see you are waiting."
	};
} else {
	BUZZ_Reinsert_queue = BUZZ_Reinsert_queue select { (_x select 0) isNotEqualTo _unit };
};
publicVariable "BUZZ_Reinsert_queue";
["BUZZ_Reinsert_reply", [_message], _unit] call CBA_fnc_targetEvent;
