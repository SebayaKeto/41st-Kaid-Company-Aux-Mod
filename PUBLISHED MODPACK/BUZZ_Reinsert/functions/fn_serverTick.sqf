// Takes troopers off the list once they board a LAAT/i, die, disconnect or leave the area.
if (BUZZ_Reinsert_queue isEqualTo []) exitWith {};

private _keep = BUZZ_Reinsert_queue select {
	_x params ["_unit", "_terminal"];
	private _stay = !isNull _unit
		&& { alive _unit }
		&& { isPlayer _unit || { _unit getVariable ["BUZZ_Reinsert_test", false] } }
		&& { !([objectParent _unit] call BUZZ_Reinsert_fnc_isLaati) };

	if (_stay && { BUZZ_Reinsert_clearDistance > 0 } && { !isNull _terminal } && { _unit distance _terminal > BUZZ_Reinsert_clearDistance }) then {
		_stay = false;
		["BUZZ_Reinsert_reply", ["You left the area, so your reinsert request was cancelled."], _unit] call CBA_fnc_targetEvent;
	};
	_stay
};

if (count _keep < count BUZZ_Reinsert_queue) then {
	BUZZ_Reinsert_queue = _keep;
	publicVariable "BUZZ_Reinsert_queue";
};
