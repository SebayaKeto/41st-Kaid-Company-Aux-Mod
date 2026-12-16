// LAAT carry state and actions. The server is the single authority over slots ("attach", "release",
// "releaseAll"); the physical attach/drop runs on the cargo's owner ("attachLocal", "dropLocal") because
// orientation, lock and velocity commands need a local vehicle.
// ["attach", _laat, _slot, _cargo] remoteExecCall ["FST_Raider_fnc_laatCarryServer", 2];
params ["_mode","_laat",["_slot",-1],["_cargo",objNull],["_extra",[]]];
private _remote=isMultiplayer && {isRemoteExecuted};

// Owner-side halves; only the server may order them.
if (_mode in ["attachLocal","dropLocal"] && {_remote} && {remoteExecutedOwner!=2}) exitWith {};
if (_mode=="attachLocal") exitWith {
    if (isNull _cargo || {isNull _laat}) exitWith {};
    // Invulnerable while loaded; the previous setting is public so a later owner can restore it.
    if (isNil {_cargo getVariable "FST_laatCarryDamage"}) then {_cargo setVariable ["FST_laatCarryDamage",isDamageAllowed _cargo,true]};
    _cargo allowDamage false;
    _cargo attachTo [_laat,_extra];
    _cargo setVectorDirAndUp [[0,1,0],[0,0,1]];
    _cargo engineOn false;
    // Crew stay aboard but can neither drive nor get out until released.
    _cargo lock 2;
};
if (_mode=="dropLocal") exitWith {
    if (isNull _cargo) exitWith {};
    private _pos=getPosASL _cargo;
    if (!isNull attachedTo _cargo) then {detach _cargo};
    // Start the fall a few metres below the slot so it clears the LAAT, but never below the ground.
    _pos set [2,((_pos select 2)-3) max ((getTerrainHeightASL _pos)+0.2)];
    _cargo setPosASL _pos;
    _cargo lock _extra;
    _cargo allowDamage (_cargo getVariable ["FST_laatCarryDamage",true]);
    _cargo setVariable ["FST_laatCarryDamage",nil,true];
    // Leave with the LAAT's momentum; a drop from height is meant to hurt.
    _cargo setVelocity (velocity _laat);
};

if (!isServer || {isNull _laat}) exitWith {};
// Requests from clients must come from the LAAT pilot's machine.
if (_remote && {remoteExecutedOwner!=owner driver _laat}) exitWith {};
private _cfg=[_laat] call FST_Raider_fnc_laatCarryConfig;
if (_cfg isEqualTo []) exitWith {};
_cfg params ["_slots","_zAdjust"];
private _carry=+(_laat getVariable ["FST_laatCarry",_slots apply {objNull}]);
private _before=+_carry;
private _fnc_release={
    params ["_c"];
    ["dropLocal",_laat,-1,_c,_c getVariable ["FST_laatCarryLock",0]] remoteExecCall ["FST_Raider_fnc_laatCarryServer",_c];
    _c setVariable ["FST_laatCarrier",nil,true];
};
// Drop any cargo destroyed while carried (deleted cargo already reads as an empty slot).
// Not "not attached": the owner may still be processing a fresh attach.
{
    if (!isNull _x && {!alive _x}) then {[_x] call _fnc_release;_carry set [_forEachIndex,objNull]};
} forEach _carry;

switch (_mode) do {
    case "attach": {
        if (_slot<0 || {_slot>=count _slots} || {!isNull (_carry param [_slot,objNull])}) exitWith {};
        if (!alive _cargo || {getNumber (configOf _cargo >> "FST_laatCarryable")!=1} || {!isNull attachedTo _cargo}
            || {!isNull (_cargo getVariable ["FST_laatCarrier",objNull])}) exitWith {};
        // Cargo top sits 0.3 m under the LAAT's lowest point, plus the per-slot adjustment.
        (_slots select _slot) params ["_sx","_sy"];
        private _z=(((boundingBoxReal _laat) select 0) select 2)-(((boundingBoxReal _cargo) select 1) select 2)-0.3+(_zAdjust param [_slot,0]);
        _cargo setVariable ["FST_laatCarryLock",locked _cargo];
        _cargo setVariable ["FST_laatCarrier",_laat,true];
        _carry set [_slot,_cargo];
        ["attachLocal",_laat,_slot,_cargo,[_sx,_sy,_z]] remoteExecCall ["FST_Raider_fnc_laatCarryServer",_cargo];
    };
    case "release": {
        private _c=_carry param [_slot,objNull];
        if (!isNull _c) then {[_c] call _fnc_release;_carry set [_slot,objNull]};
    };
    case "releaseAll": {
        {if (!isNull _x) then {[_x] call _fnc_release;_carry set [_forEachIndex,objNull]}} forEach _carry;
    };
};
if !(_carry isEqualTo _before) then {_laat setVariable ["FST_laatCarry",_carry,true]};
