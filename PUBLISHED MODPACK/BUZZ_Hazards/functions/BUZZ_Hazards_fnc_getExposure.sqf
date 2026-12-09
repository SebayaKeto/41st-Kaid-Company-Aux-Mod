// Get exposure
params ["_unit", "_zones", "_hazard"];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
private _p = _def get "prefix";
// Altitude ceiling
private _ceiling = [_def, "maxAltitude", 0] call BUZZ_Hazards_fnc_val;
if (_ceiling > 0 && {((getPosASL _unit) select 2) > _ceiling}) exitWith {[-1, false, false]};
private _tierVar = _p + "_tier";
private _areaVar = _p + "_areas";
private _tier = -1;
private _safe = false;
private _decon = false;
{
    private _zoneTier = _x getVariable [_tierVar, 0];
    if (((_x getVariable [_areaVar, []]) findIf {_unit inArea _x}) > -1) then {
        switch (_zoneTier) do {
            case -2: {_safe = true};
            case -1: {_decon = true};
            default {_tier = _tier max _zoneTier};
        };
    };
} forEach _zones;
[_tier, _safe, _decon]
