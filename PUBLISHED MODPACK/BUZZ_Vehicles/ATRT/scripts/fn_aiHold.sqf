// =============================================================================
//  BUZZ AT-RT — fn_aiHold.sqf
// =============================================================================
// AI features are stored per machine, so this runs on every machine.

params [["_a", objNull, [objNull]]];
if (isNull _a) exitWith {};

private _features = ["MOVE", "PATH", "FSM", "TARGET", "AUTOTARGET", "AUTOCOMBAT", "COVER", "SUPPRESSION", "WEAPONAIM"];

// Rider, LAAT/i scripted walk, or Zeus remote control
private _free = alive (_a getVariable ["rider", objNull])
    || { _a getVariable ["BUZZ_aiScripted", false] }
    || { !isNull (_a getVariable ["BIS_fnc_moduleRemoteControl_owner", objNull]) };

private _held = _a getVariable ["BUZZ_aiHeld", false];

if (_free) exitWith {
    if (_held) then {
        _a setVariable ["BUZZ_aiHeld", false];
        { _a enableAI _x; } forEach _features;
    };
};

{ _a disableAI _x; } forEach _features;
if (_held) exitWith {};
_a setVariable ["BUZZ_aiHeld", true];

// Stop on release
if (local _a && { alive _a } && { !(_a getVariable ["BUZZ_dying", false]) }) then {
    _a allowFleeing 0;
    doStop _a;
    if (abs (speed _a) > 1) then {
        _a setVelocity [0, 0, (velocity _a) select 2];
        [_a, ""] remoteExec ["switchMove", 0];
    };
};
