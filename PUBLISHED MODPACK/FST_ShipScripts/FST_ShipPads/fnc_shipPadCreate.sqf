/*
    FST_fnc_shipPadCreate
    Server only (CBA server event "FST_shipPad_create" from the Zeus module).
    Places FST_GAR_LandingPad_Gweem + OPTRE_RS_ConsoleCorvette_SysGreen, links them,
    registers the pad with the vehicle spawner and the repair zones, and gives every
    client (including JIP) the console's spawner action.

    params: [_posASL, _dir, _name, _radius, _zeusOwner]
      _radius   - repair zone radius in metres, 0 = no repair zone
      _zeusOwner - clientOwner of the Zeus, for feedback messages
*/
params ["_posASL", ["_dir", 0], ["_name", ""], ["_radius", 25], ["_owner", 0]];
if (!isServer) exitWith {};

private _padClass     = "FST_GAR_LandingPad_Gweem";
private _consoleClass = "OPTRE_RS_ConsoleCorvette_SysGreen";

private _feedback = {
    params ["_msg"];
    if (_owner > 0) then { ["FST_shipPad_feedback", [_msg], _owner] call CBA_fnc_ownerEvent; };
};

if !(isClass (configFile >> "CfgVehicles" >> _padClass)) exitWith {
    [format ["Ship Pad: %1 is not loaded on the server.", _padClass]] call _feedback;
};
if !(isClass (configFile >> "CfgVehicles" >> _consoleClass)) exitWith {
    [format ["Ship Pad: %1 is not loaded on the server.", _consoleClass]] call _feedback;
};

FST_ShipPad_counter = (missionNamespace getVariable ["FST_ShipPad_counter", 0]) + 1;
private _id = format ["FST_ShipPad_%1", FST_ShipPad_counter];
if (_name isEqualTo "") then { _name = format ["Ship Pad %1", FST_ShipPad_counter]; };

// --- Pad: level, at the clicked surface (works on terrain and on ship decks) ---
// Reference layout (Eden, pad heading 0): pad origin sits 0.953759 m above the
// surface; console sits on the surface 16.10 m right / 9.37 m back of the pad centre,
// facing the same way as the pad.
private _padHeight     = 0.953759;
private _consoleOffset = [16.0959, -9.37061];
private _consoleRelDir = 0;   // console heading relative to the pad
private _vehicleRelDir = 90;  // spawned vehicle heading relative to the pad (matches the console facing)

private _padPos = _posASL vectorAdd [0, 0, _padHeight];
private _pad = createVehicle [_padClass, ASLToATL _padPos, [], 0, "CAN_COLLIDE"];
_pad setDir _dir;
_pad setPosASL _padPos;
_pad setVectorUp [0, 0, 1];
_pad allowDamage false;

// --- Console: at the reference offset, rotated with the pad's heading, dropped onto
//     whatever surface is there (terrain or deck), same facing as the reference layout ---
private _conGuess = _pad modelToWorldWorld [_consoleOffset select 0, _consoleOffset select 1, 0];
_conGuess set [2, _posASL select 2];

private _hits = lineIntersectsSurfaces [
    _conGuess vectorAdd [0, 0, 5], _conGuess vectorAdd [0, 0, -5],
    _pad, objNull, true, 1, "GEOM", "VIEW"
];
private _conPos = if (_hits isEqualTo []) then { _conGuess } else { (_hits select 0) select 0 };

private _console = createVehicle [_consoleClass, ASLToATL _conPos, [], 0, "CAN_COLLIDE"];
_console setDir ((_dir + _consoleRelDir) % 360);
_console setPosASL _conPos;
_console setVectorUp [0, 0, 1];
_console allowDamage false;

// --- Link + register (all public, so JIP clients get them) ---
_pad setVariable ["FST_ShipPad_id",      _id,      true];
_pad setVariable ["FST_ShipPad_name",    _name,    true];
_pad setVariable ["FST_ShipPad_radius",  _radius,  true];
_pad setVariable ["FST_ShipPad_vehRelDir", _vehicleRelDir, true];
_pad setVariable ["FST_ShipPad_console", _console, true];
_console setVariable ["FST_ShipPad_pad", _pad, true];

// The spawner resolves pads by variable name; this makes the new pad resolvable too.
missionNamespace setVariable [_id, _pad, true];

private _pads = (missionNamespace getVariable ["FST_ShipPad_pads", []]) select { !isNull _x };
_pads pushBack _pad;
missionNamespace setVariable ["FST_ShipPad_pads", _pads, true];

// Deleting the pad in Zeus also removes its console and unregisters it.
// (Readers also skip null pads, so nothing breaks if this handler doesn't fire.)
_pad addEventHandler ["Deleted", {
    params ["_pad"];
    private _console = _pad getVariable ["FST_ShipPad_console", objNull];
    if (!isNull _console) then { deleteVehicle _console; };
    private _id = _pad getVariable ["FST_ShipPad_id", ""];
    if (_id != "") then { missionNamespace setVariable [_id, nil, true]; };
    missionNamespace setVariable [
        "FST_ShipPad_pads",
        (missionNamespace getVariable ["FST_ShipPad_pads", []]) select { !isNull _x && { _x != _pad } },
        true
    ];
}];

{ _x addCuratorEditableObjects [[_pad, _console], false]; } forEach allCurators;

// Spawner action on every client; JIP-queued against the console, so it is
// dropped from the queue automatically when the console is deleted.
[_console] remoteExec ["FST_fnc_shipPadAddConsoleAction", 0, _console];

private _zoneText = if (_radius > 0) then { format ["repair zone %1 m", _radius] } else { "no repair zone" };
[format ["Ship Pad: placed '%1' (%2).", _name, _zoneText]] call _feedback;

_pad
