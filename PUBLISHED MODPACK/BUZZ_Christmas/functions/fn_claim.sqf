private _token = missionNamespace getVariable ["BUZZ_Christmas_token", ""];
if (_token isEqualTo "") exitWith {};
missionNamespace setVariable ["BUZZ_Christmas_token", ""];
["BUZZ_Christmas_claim", [_token, player]] call CBA_fnc_serverEvent;
