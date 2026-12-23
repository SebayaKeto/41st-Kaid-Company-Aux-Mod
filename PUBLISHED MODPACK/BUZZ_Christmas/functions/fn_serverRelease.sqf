params [["_token", "", [""]]];
if (!isServer || { isNil "BUZZ_Christmas_pending" } || { !(_token in BUZZ_Christmas_pending) }) exitWith {};

(BUZZ_Christmas_pending deleteAt _token) params ["_crate"];
if (isNull _crate) exitWith {};
_crate setVariable ["BUZZ_Christmas_holder", nil];
[objNull, _crate] call ace_common_fnc_claimSafeServer;
