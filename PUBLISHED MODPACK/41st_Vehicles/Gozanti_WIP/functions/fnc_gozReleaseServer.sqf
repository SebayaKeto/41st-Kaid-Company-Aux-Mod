// BUZZ_fnc_gozReleaseServer
if (!isServer) exitWith {};
params ["_goz", ["_mode", "all"], ["_silent", false]];

private _list = (_goz getVariable ["BUZZ_goz_cargo", []]) select { !isNull _x };
if (_list isEqualTo []) exitWith {};

private _slots = _list apply { _x getVariable ["BUZZ_goz_slot", 0] };
private _drop = switch (_mode) do {
    case "last":  { [_list select (count _list - 1)] };
    case "front": { [_list select (_slots find (selectMin _slots))] };
    case "back":  { [_list select (_slots find (selectMax _slots))] };
    default       { +_list };
};
private _vel = velocity _goz;

{
    private _cargo = _x;
    detach _cargo;
    _cargo setVariable ["BUZZ_goz_slot", nil, true];
    [_cargo, _vel] remoteExec ["setVelocity", _cargo];
    if (BUZZ_Goz_protectCargo) then {
        [_cargo, true] remoteExec ["allowDamage", _cargo];
        { [_x, true] remoteExec ["allowDamage", _x]; } forEach crew _cargo;
    };
} forEach _drop;

_goz setVariable ["BUZZ_goz_cargo", _list - _drop, true];

if (!_silent && {!isNull _goz}) then {
    playSound3D ["3AS\3AS_LAATC\data\SFX\clamp.wss", _goz, false, getPosASL _goz, 5, 0.8, 300];
};
