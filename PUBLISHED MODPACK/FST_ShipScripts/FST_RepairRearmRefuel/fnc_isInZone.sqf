/*
    FST_fnc_RRR_isInZone
    Returns true if a position (ATL) is inside any registered service zone:
    a mission trigger registered with FST_fnc_initTrigger, or a Zeus-placed
    ship pad's repair radius (FST_ShipPad_pads, radius 0 = no zone).
*/
params ["_pos"];

private _triggers = missionNamespace getVariable ["FST_RRR_triggers", []];
private _inTrigger = (_triggers findIf {
    !isNull _x && {
        private _area = triggerArea _x;
        (_pos distance2D (getPosATL _x)) < ((_area select 0) max (_area select 1))
    }
}) != -1;
if (_inTrigger) exitWith { true };

private _posASL = ATLToASL _pos;
((missionNamespace getVariable ["FST_ShipPad_pads", []]) findIf {
    !isNull _x && {
        private _r = _x getVariable ["FST_ShipPad_radius", 25];
        _r > 0 && { (_posASL distance (getPosASL _x)) < _r }
    }
}) != -1
