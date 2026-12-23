#define LOCK_TIME 60

params [["_crate", objNull, [objNull]], ["_unit", objNull, [objNull]]];
if (!isServer || { isNull _unit } || { !isPlayer _unit }) exitWith {};

private _deny = {
	params ["_message"];
	["BUZZ_Christmas_denied", [_crate, _message], _unit] call CBA_fnc_targetEvent;
};

if (isNull _crate) exitWith { ["This present has already been opened."] call _deny };
if !([_unit] call ace_common_fnc_isAwake) exitWith { ["You can't open a present right now."] call _deny };
if (_unit distance _crate > 10) exitWith { ["You are too far from the present."] call _deny };

// ---- One Player At A Time ----
private _uid = getPlayerUID _unit;
(_crate getVariable ["BUZZ_Christmas_holder", ["", "", 0]]) params ["_holderToken", "_holderUid", "_holderTime"];
private _isHeld = _holderToken isNotEqualTo ""
	&& { _holderUid isNotEqualTo _uid }
	&& { time - _holderTime < LOCK_TIME }
	&& { allPlayers findIf { getPlayerUID _x isEqualTo _holderUid } > -1 };
if (_isHeld) exitWith { ["Someone else is opening this present."] call _deny };

// ---- Roll ----
private _crateId = getText (configOf _crate >> "BUZZ_Christmas_crateId");
private _entry = _crate getVariable ["BUZZ_Christmas_entry", []];
if (_entry isEqualTo []) then {
	_entry = [[_crateId] call BUZZ_Christmas_fnc_getLoot] call BUZZ_Christmas_fnc_roll;
	_crate setVariable ["BUZZ_Christmas_entry", _entry];
};
if (_entry isEqualTo []) exitWith { ["This present is empty."] call _deny };

// ---- Lock ----
if (isNil "BUZZ_Christmas_pending") then {
	BUZZ_Christmas_pending = createHashMap;
	BUZZ_Christmas_tokenCount = 0;
};
private _token = _holderToken;
if (_holderUid isNotEqualTo _uid || { !(_holderToken in BUZZ_Christmas_pending) }) then {
	BUZZ_Christmas_pending deleteAt _holderToken;
	BUZZ_Christmas_tokenCount = BUZZ_Christmas_tokenCount + 1;
	_token = format ["%1_%2", _uid, BUZZ_Christmas_tokenCount];
};
BUZZ_Christmas_pending set [_token, [_crate, _crateId, _entry, _uid]];
_crate setVariable ["BUZZ_Christmas_holder", [_token, _uid, time]];
[objNull, _crate] call ace_common_fnc_claimSafeServer;
[_unit, _crate] call ace_common_fnc_claimSafeServer;

["BUZZ_Christmas_spin", [_crate, _entry, _token], _unit] call CBA_fnc_targetEvent;
