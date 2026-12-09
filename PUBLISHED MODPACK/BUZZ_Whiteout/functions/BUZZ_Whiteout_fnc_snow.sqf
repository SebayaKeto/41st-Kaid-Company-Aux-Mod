// Snow
params ["_level"];
if !(missionNamespace getVariable ["BUZZ_Whiteout_snow", true]) then {_level = 0};
private _ps = missionNamespace getVariable ["BUZZ_WO_snowSource", objNull];
if (_level == 0) exitWith {
    if (!isNull _ps) then {deleteVehicle _ps};
    BUZZ_WO_snowSource = objNull;
};
private _pos = getPosATL player;
if (isNull _ps) then {
    _ps = "#particlesource" createVehicleLocal _pos;
    BUZZ_WO_snowSource = _ps;
    BUZZ_WO_snowLevel = -1;
};
_ps setPos _pos;

// Wind drift
private _drift = wind vectorMultiply ([0.5, 0.8, 1.2] select (_level - 1));
if (_level == 3 && {vectorMagnitude _drift < 5}) then {_drift = _drift vectorAdd [4, 3, 0]};
if (vectorMagnitude _drift > 9) then {_drift = (vectorNormalized _drift) vectorMultiply 9};
_ps setParticleParams [
    ["\A3\data_f\ParticleEffects\Universal\Universal.p3d", 16, 12, 8, 1], "", "Billboard",
    1, 7,
    [0, 0, 9],
    [_drift select 0, _drift select 1, [-1.2, -1.8, -2.5] select (_level - 1)],
    3, 1.7, 1, 1,
    [[0.07, 0.08, 0.1] select (_level - 1)],
    [[1, 1, 1, 1]],
    [1], 0.3, 1, "", "", player
];
if (BUZZ_WO_snowLevel != _level) then {
    BUZZ_WO_snowLevel = _level;
    _ps setParticleRandom [1, [22, 22, 4], [0.6, 0.6, 0.4], 0, 0.02, [0, 0, 0, 0.1], 0.5, 0.6];
    _ps setParticleCircle [0, [0, 0, 0]];
    _ps setDropInterval ([0.008, 0.003, 0.0008] select (_level - 1));
};
