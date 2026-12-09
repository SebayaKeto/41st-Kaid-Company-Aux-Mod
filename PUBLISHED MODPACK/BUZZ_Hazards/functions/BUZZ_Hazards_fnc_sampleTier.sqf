// Sample tier
params ["_hazard", "_pos"];
private _p = ([_hazard] call BUZZ_Hazards_fnc_def) get "prefix";
private _tierVar = _p + "_tier";
private _areaVar = _p + "_areas";
private _tier = -1;
private _shielded = false;
private _decon = false;
{
    private _zoneTier = _x getVariable [_tierVar, 0];
    if (((_x getVariable [_areaVar, []]) findIf {_pos inArea _x}) > -1) then {
        if (_zoneTier == -1) then {_decon = true};
        if (_zoneTier < 0) then {_shielded = true} else {_tier = _tier max _zoneTier};
    };
} forEach (missionNamespace getVariable [_p + "_activeZones", []]);
if (_decon) exitWith {-2};
[_tier, -1] select _shielded
