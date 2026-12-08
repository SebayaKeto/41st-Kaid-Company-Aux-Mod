/*
    FST_fnc_shipPadAddConsoleAction
    Runs on every client (remoteExec from FST_fnc_shipPadCreate, JIP-queued).
    Adds "Open Vehicle Spawner" to a Zeus-placed console. Opens the spawner with the
    console's own pad pre-selected.
*/
params [["_console", objNull]];
if (!hasInterface || { isNull _console }) exitWith {};
if (_console getVariable ["FST_ShipPad_actionAdded", false]) exitWith {};
_console setVariable ["FST_ShipPad_actionAdded", true];

_console addAction [
    "<t color='#4dd2ff'>Open Vehicle Spawner</t>",
    {
        params ["_target"];
        [_target getVariable ["FST_ShipPad_pad", objNull]] call FST_fnc_openGUI;
    },
    nil,
    6,
    true,
    true,
    "",
    "!isNull (_target getVariable ['FST_ShipPad_pad', objNull]) && { isNull (findDisplay 9900) }",
    5
];
