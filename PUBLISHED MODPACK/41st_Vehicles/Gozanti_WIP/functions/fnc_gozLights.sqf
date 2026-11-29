// BUZZ_fnc_gozLights
params ["_veh"];
if (!hasInterface) exitWith {};

// ---- Setup ----
_veh setVariable ["BUZZ_goz_lightObjs", [objNull, objNull, objNull]];
_veh addEventHandler ["Deleted", {
    { deleteVehicle _x } forEach ((_this select 0) getVariable ["BUZZ_goz_lightObjs", []]);
}];

// ---- Update ----
addMissionEventHandler ["EachFrame", {
    _thisArgs params ["_veh"];
    if (isNull _veh) exitWith { removeMissionEventHandler [_thisEvent, _thisEventHandler]; };
    private _objs = _veh getVariable ["BUZZ_goz_lightObjs", []];
    {
        _x params ["_from", "_to"];
        private _l = _objs select _forEachIndex;
        if (alive _veh && {_veh getVariable [format ["BUZZ_goz_light%1", _forEachIndex], false]}) then {
            if (isNull _l) then {
                _l = "#lightreflector" createVehicleLocal [0, 0, 0];
                _l setLightColor [1, 1, 1];
                _l setLightAmbient [0.07, 0.075, 0.1];
                _l setLightIntensity 750000;
                _l setLightConePars [50, 16, 8];
                _l setLightAttenuation [1, 0, 0, 0.5, 450, 600];
                _l setLightUseFlare true;
                _l setLightFlareSize 2;
                _l setLightFlareMaxDistance 600;
                _l setLightDayLight false;
                _l attachTo [_veh, [0, 0, 0], _from];
                _objs set [_forEachIndex, _l];
            };
            private _dir = if (_to isEqualType []) then {
                ((_veh selectionPosition ["usti hlavne rl", "Memory"]) vectorAdd (_veh selectionPosition ["usti hlavne rr", "Memory"])) vectorMultiply 0.5 vectorDiff _to
            } else {
                (_veh selectionPosition [_to, "Memory"]) vectorDiff (_veh selectionPosition [_from, "Memory"])
            };
            private _side = _dir vectorCrossProduct [0, 0, 1];
            if (vectorMagnitude _side < 0.001) then { _side = [1, 0, 0]; };
            _l setVectorDirAndUp [_dir, _side vectorCrossProduct _dir];
        } else {
            if (!isNull _l) then {
                deleteVehicle _l;
                _objs set [_forEachIndex, objNull];
            };
        };
    } forEach [
        ["konec hlavne l", "usti hlavne l"],
        ["usti hlavne rl", [-0.002, -21.0675, 4.875]],
        ["konec hlavne ur", "usti hlavne ur"]
    ];
}, [_veh]];
