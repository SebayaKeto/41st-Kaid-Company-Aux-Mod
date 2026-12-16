// Opts a vehicle into driver strafing: hold Q/E to slide sideways on top of the current motion,
// double-tap for a short evasive dash. Call on every machine (e.g. from the vehicle's init event).
// Keys are CBA keybinds (Configure > Controls > Configure Addons > FST Vehicles); input and motion
// are handled by FST_Raider_fnc_strafeKeys on the driver's client.
// [_vehicle, _holdSpeed, _dashSpeed, _dashTime, _cooldown] call FST_Raider_fnc_strafe;
params [
    ["_vehicle",objNull,[objNull]],
    ["_holdSpeed",20,[0]],  // m/s sideways while a key is held
    ["_dashSpeed",30,[0]],  // m/s sideways at the start of a dash, easing to 0
    ["_dashTime",0.667,[0]], // seconds a dash lasts (distance = speed * time / 2, about 10 m)
    ["_cooldown",2,[0]]     // seconds between dashes
];
if (isNull _vehicle) exitWith {false};
_vehicle setVariable ["FST_strafe",[_holdSpeed,_dashSpeed,_dashTime,_cooldown]];
true
