if (isServer) then {
	["BUZZ_Reinsert_request", { _this call BUZZ_Reinsert_fnc_serverRequest }] call CBA_fnc_addEventHandler;
};

if (hasInterface) then {
	["BUZZ_Reinsert_reply", {
		params ["_message"];
		hint _message;
	}] call CBA_fnc_addEventHandler;
};
