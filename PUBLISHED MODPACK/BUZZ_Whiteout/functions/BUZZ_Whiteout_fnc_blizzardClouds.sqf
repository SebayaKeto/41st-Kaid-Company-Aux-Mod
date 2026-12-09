// Blizzard fog bank
private _sources = missionNamespace getVariable ["BUZZ_WO_cloudSources", createHashMap];
private _wanted = [];
private _cam = positionCameraToWorld [0, 0, 0];
private _on = ["blizzard"] call BUZZ_Hazards_fnc_isOn && {missionNamespace getVariable ["BUZZ_Whiteout_snow", true]};
private _ceiling = missionNamespace getVariable ["BUZZ_Blizzard_ceiling", 1000];

if (_on) then {
    {
        private _zone = _x;
        if ((_zone getVariable ["BUZZ_Blizzard_tier", 0]) < 0) then {continue};
        {
            // Area
            private _area = _x;
            private _center = [];
            private _a = 50; private _b = 50;
            if (_area isEqualType objNull) then {
                if (isNull _area) then {continue};
                _center = getPosATL _area;
                (triggerArea _area) params [["_ta", 50], ["_tb", 50]];
                _a = _ta; _b = _tb;
            } else {
                _center = _area select 0;
                if (_center isEqualType objNull) then {_center = getPosATL _center};
                _a = _area param [1, 50]; _b = _area param [2, 50];
            };
            if ((_a max _b) > 3000) then {continue};
            if ((_cam distance2D _center) > ((_a max _b) + 3000)) then {continue};
            private _key = format ["%1_%2", netId _zone, _forEachIndex];
            if (netId _zone == "0:0") then {_key = format ["%1_%2", str _zone, _forEachIndex]};
            _wanted pushBack _key;

            private _ps = _sources getOrDefault [_key, objNull];
            if (isNull _ps) then {
                _ps = "#particlesource" createVehicleLocal [0, 0, 0];
                _sources set [_key, _ps];
            };
            // Height
            private _asl = AGLToASL [_center select 0, _center select 1, 0];
            private _z = (_asl select 2) + 15;
            if (_ceiling > 0) then {_z = _z min (_ceiling - 10)};
            _ps setPosASL [_asl select 0, _asl select 1, _z];

            private _drift = wind vectorMultiply 0.6;
            _ps setParticleParams [
                ["\A3\data_f\ParticleEffects\Universal\Universal", 16, 7, 48, 1], "", "Billboard",
                1, 30,
                [0, 0, 0],
                [_drift select 0, _drift select 1, 0],
                0.05, 1.275, 1, 0,
                [25, 40, 45],
                [[0.72, 0.75, 0.8, 0], [0.72, 0.75, 0.8, 0.22], [0.72, 0.75, 0.8, 0.22], [0.72, 0.75, 0.8, 0]],
                [0], 2, 0.3, "", "", _ps
            ];
            _ps setParticleRandom [6, [_a, _b, 12], [0.5, 0.5, 0.05], 0.05, 8, [0, 0, 0, 0.05], 0, 0];
            _ps setParticleCircle [0, [0, 0, 0]];
            // Puff count
            private _count = (((_a * _b * 4) / 900) max 60) min 500;
            _ps setDropInterval (30 / _count);
        } forEach (_zone getVariable ["BUZZ_Blizzard_areas", []]);
    } forEach (missionNamespace getVariable ["BUZZ_Blizzard_activeZones", []]);
};

// Remove old sources
{
    if !(_x in _wanted) then {deleteVehicle (_sources get _x); _sources deleteAt _x};
} forEach (keys _sources);
BUZZ_WO_cloudSources = _sources;
