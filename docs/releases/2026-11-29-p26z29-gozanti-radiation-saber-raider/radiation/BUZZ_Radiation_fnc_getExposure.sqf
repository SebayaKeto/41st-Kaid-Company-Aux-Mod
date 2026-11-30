// Which active zones contain the unit
params ["_unit", "_zones"];
private _tier = -1;
private _safe = false;
private _decon = false;
{
    private _zoneTier = _x getVariable ["BUZZ_Radiation_tier", 1];
    if (((_x getVariable ["BUZZ_Radiation_areas", []]) findIf {_unit inArea _x}) > -1) then {
        switch (_zoneTier) do {
            case -2: {_safe = true};
            case -1: {_decon = true};
            default {_tier = _tier max _zoneTier};
        };
    };
} forEach _zones;
// Respawn points are decontamination zones (29 Nov). Positions cached for 10 s: respawn* markers + BIS respawn positions of every side.
private _rr = missionNamespace getVariable ["BUZZ_Radiation_respawnDeconRadius", 0];
if (_rr > 0) then {
    if (CBA_missionTime > (missionNamespace getVariable ["BUZZ_Radiation_respawnCacheTime", -100]) + 10) then {
        private _pos = (allMapMarkers select {(toLower _x) find "respawn" == 0}) apply {getMarkerPos _x};
        {
            {
                private _p = switch (typeName _x) do {
                    case "OBJECT": {getPosATL _x};
                    case "STRING": {getMarkerPos _x};
                    case "ARRAY": {_x};
                    default {[]};
                };
                if (count _p >= 2) then {_pos pushBack _p};
            } forEach ([_x] call BIS_fnc_getRespawnPositions);
        } forEach [west, east, independent, civilian];
        BUZZ_Radiation_respawnPositions = _pos select {!(_x isEqualTo [0, 0, 0])};
        BUZZ_Radiation_respawnCacheTime = CBA_missionTime;
    };
    if ((missionNamespace getVariable ["BUZZ_Radiation_respawnPositions", []]) findIf {(_unit distance2D _x) < _rr} > -1) then {_decon = true};
};
[_tier, _safe, _decon]
