// BUZZ_fnc_gozFindCargo
params ["_goz"];

private _cache = _goz getVariable ["BUZZ_goz_findCache", [-1, objNull]];
if (time - (_cache select 0) < 0.5) exitWith { _cache select 1 };

private _classes = call BUZZ_fnc_gozLiftClasses;
private _gozPos = getPosASL _goz;
private _best = objNull;
private _bestDist = 1e9;

{
    private _cand = _x;
    private _pos = getPosASL _cand;
    private _flat = (_gozPos select [0, 2]) distance2D (_pos select [0, 2]);
    private _above = (_gozPos select 2) - (_pos select 2);
    if (
        alive _cand
        && {_cand != _goz}
        && {isNull attachedTo _cand}
        && {_flat <= BUZZ_Goz_pickupRadius}
        && {_above > 0 && _above <= BUZZ_Goz_pickupHeight}
        && {(_classes findIf { _cand isKindOf _x }) > -1}
    ) then {
        private _d = _gozPos distance _pos;
        if (_d < _bestDist) then { _best = _cand; _bestDist = _d; };
    };
} forEach (_goz nearEntities [["LandVehicle"], BUZZ_Goz_pickupRadius + BUZZ_Goz_pickupHeight]);

_goz setVariable ["BUZZ_goz_findCache", [time, _best]];
_best
