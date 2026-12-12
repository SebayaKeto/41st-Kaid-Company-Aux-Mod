// Build campfire
params ["_player"];
if (!isNil "BUZZ_WO_fireKey") exitWith {};
BUZZ_WO_fireKey = 0;
BUZZ_WO_fireTurn = 0;

// Local preview
private _class = "Campfire_burning_F";
private _probe = _class createVehicleLocal [0, 0, 0];
_probe setPosASL [0, 0, 1000];
private _lift = ((getPosWorld _probe) select 2) - 1000;
deleteVehicle _probe;
private _preview = createSimpleObject [_class, [0, 0, 0], true];
_preview hideObject true;

// Controls
[_player, "forceWalk", "BUZZ_Whiteout", true] call ace_common_fnc_statusEffect_set;
[_player, "blockThrow", "BUZZ_Whiteout", true] call ace_common_fnc_statusEffect_set;
["Place Campfire", "Cancel", "Rotate"] call ace_interaction_fnc_showMouseHint;
private _place = [_player, "DefaultAction", {true}, {BUZZ_WO_fireKey = 1}] call ace_common_fnc_addActionEventHandler;
private _cancel = [_player, "zoomtemp", {true}, {BUZZ_WO_fireKey = -1}] call ace_common_fnc_addActionEventHandler;
private _scroll = (findDisplay 46) displayAddEventHandler ["MouseZChanged", {BUZZ_WO_fireTurn = BUZZ_WO_fireTurn + 10 * (_this select 1); false}];

[{
    params ["_args", "_pfh"];
    _args params ["_player", "_preview", "_lift", "_class", "_place", "_cancel", "_scroll"];

    // Where you look
    private _ray = {
        params ["_from", "_to"];
        (lineIntersectsSurfaces [_from, _to, _player, _preview, true, 1, "VIEW", "GEOM"]) param [0, []]
    };
    private _eye = eyePos _player;
    private _look = (AGLToASL positionCameraToWorld [0, 0, 0]) vectorFromTo (AGLToASL positionCameraToWorld [0, 0, 10]);
    private _end = _eye vectorAdd (_look vectorMultiply 3.5);
    private _hit = [_eye, _end] call _ray;
    if (_hit isEqualTo [] || {((_hit select 1) select 2) < 0.8}) then {
        if (_hit isNotEqualTo []) then {_end = (_hit select 0) vectorAdd ((_hit select 1) vectorMultiply 0.4)};
        _hit = [_end, _end vectorAdd [0, 0, -6]] call _ray;
    };

    // Valid spot
    private _ok = _hit isNotEqualTo [];
    private _pos = [0, 0, 0];
    private _up = [0, 0, 1];
    private _dir = getDir _player + BUZZ_WO_fireTurn;
    if (_ok) then {
        _hit params ["_ground", "_normal", "", "_parent"];
        _up = _normal;
        _pos = _ground vectorAdd (_up vectorMultiply _lift);
        _ok = (_up select 2) >= 0.8
            && {_ground vectorDistance (getPosASL _player) <= 4.5}
            && {isNull _parent || {!(_parent isKindOf "AllVehicles")}}
            && {!(surfaceIsWater _ground) || {(_ground select 2) > 0.5}};
    };
    _preview hideObject !_ok;
    if (_ok) then {
        _preview setDir _dir;
        _preview setVectorUp _up;
        _preview setPosWorld _pos;
    };

    // Still able to build
    if (
        _player != ACE_player
        || {!([_player] call BUZZ_Whiteout_fnc_canBuildFire)}
        || {!([_player, objNull, []] call ace_common_fnc_canInteractWith)}
    ) then {BUZZ_WO_fireKey = -1};
    if (BUZZ_WO_fireKey == 1 && {!_ok}) then {BUZZ_WO_fireKey = 0};
    if (BUZZ_WO_fireKey == 0) exitWith {};

    // End placement
    [_pfh] call CBA_fnc_removePerFrameHandler;
    [_player, "forceWalk", "BUZZ_Whiteout", false] call ace_common_fnc_statusEffect_set;
    [_player, "blockThrow", "BUZZ_Whiteout", false] call ace_common_fnc_statusEffect_set;
    [] call ace_interaction_fnc_hideMouseHint;
    [_player, "DefaultAction", _place] call ace_common_fnc_removeActionEventHandler;
    [_player, "zoomtemp", _cancel] call ace_common_fnc_removeActionEventHandler;
    (findDisplay 46) displayRemoveEventHandler ["MouseZChanged", _scroll];
    if (BUZZ_WO_fireKey < 0) exitWith {
        deleteVehicle _preview;
        BUZZ_WO_fireKey = nil;
    };

    // Build
    [missionNamespace getVariable ["BUZZ_Whiteout_fireBuildTime", 10], [_player, _preview, _class, _pos, _dir, _up], {
        (_this select 0) params ["_player", "_preview", "_class", "_pos", "_dir", "_up"];
        deleteVehicle _preview;
        BUZZ_WO_fireKey = nil;
        private _item = missionNamespace getVariable ["BUZZ_Whiteout_fireItem", ""];
        if (_item != "" && {!(_item in (items _player))}) exitWith {};
        private _used = _item != "" && {missionNamespace getVariable ["BUZZ_Whiteout_fireConsume", true]};
        if (_used) then {_player removeItem _item};
        private _fire = createVehicle [_class, [0, 0, 0], [], 0, "CAN_COLLIDE"];
        _fire setDir _dir;
        _fire setVectorUp _up;
        _fire setPosWorld _pos;
        _fire setVariable ["BUZZ_Whiteout_campfire", true, true];
        _fire setVariable ["BUZZ_Whiteout_fireKit", ["", _item] select _used, true];
        _fire inflame true;
        ["BUZZ_Whiteout_fireBuilt", [_fire]] call CBA_fnc_serverEvent;
    }, {
        deleteVehicle (_this select 0 select 1);
        BUZZ_WO_fireKey = nil;
    }, "Building campfire...", {[_this select 0 select 0] call BUZZ_Whiteout_fnc_canBuildFire}] call ace_common_fnc_progressBar;
    _player playActionNow "Medic";
}, 0, [_player, _preview, _lift, _class, _place, _cancel, _scroll]] call CBA_fnc_addPerFrameHandler;
