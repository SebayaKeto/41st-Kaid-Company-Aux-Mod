/*
    FST_fnc_padSpawnPos
    Returns the ASL position a vehicle should be placed at for a pad.
    Mission pads (Logics) keep the old behaviour: the pad's own position.
    Zeus-placed landing pads: the top surface of the pad model at its centre,
    so vehicles sit on the pad rather than inside it.
    params: [_pad]
*/
params ["_pad"];
private _base = getPosASL _pad;
if (isNil { _pad getVariable "FST_ShipPad_id" }) exitWith { _base };

private _hits = lineIntersectsSurfaces [
    _base vectorAdd [0, 0, 10], _base vectorAdd [0, 0, -1],
    objNull, objNull, true, 10, "GEOM", "VIEW"
];
private _idx = _hits findIf { (_x select 2) isEqualTo _pad };
if (_idx < 0) exitWith { _base };
(_hits select _idx) select 0
