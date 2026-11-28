// BUZZ_fnc_gozClampServer
if (!isServer) exitWith {};
params ["_goz", "_cargo"];

if (!alive _goz || {!alive _cargo} || {!isNull attachedTo _cargo}) exitWith {};
if ((call BUZZ_fnc_gozLiftClasses) findIf { _cargo isKindOf _x } < 0) exitWith {};

private _list = (_goz getVariable ["BUZZ_goz_cargo", []]) select { alive _x && {attachedTo _x == _goz} };
if (count _list >= BUZZ_Goz_maxCargo) exitWith {};

private _used = _list apply { _x getVariable ["BUZZ_goz_slot", -1] };
private _slot = 0;
while { _slot in _used } do { _slot = _slot + 1; };

_cargo attachTo [_goz, [_goz, _cargo, _slot] call BUZZ_fnc_gozSlotOffset];
_cargo setVectorDirAndUp [[0, 1, 0], [0, 0, 1]];
_cargo setVariable ["BUZZ_goz_slot", _slot, true];

if (BUZZ_Goz_protectCargo) then {
    [_cargo, false] remoteExec ["allowDamage", _cargo];
    { [_x, false] remoteExec ["allowDamage", _x]; } forEach crew _cargo;
};

_list pushBack _cargo;
_goz setVariable ["BUZZ_goz_cargo", _list, true];

playSound3D ["3AS\3AS_LAATC\data\SFX\clamp.wss", _goz, false, getPosASL _goz, 5, 1, 300];
