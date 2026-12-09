// Breath
params ["_unit"];
private _eyes = _unit worldToModel (ASLToAGL eyePos _unit);
private _dir = eyeDirection _unit;
private _first = _unit == player && {cameraView != "EXTERNAL"};
drop [
    ["\A3\data_f\ParticleEffects\Universal\Universal", 16, 7, 48, 1], "", "Billboard",
    1, 1.6,
    _eyes vectorAdd ([[0, 0.15, -0.1], [0, 0.45, -0.18]] select _first),
    (_dir vectorMultiply 0.35) vectorAdd [0, 0, 0.05],
    0, 1.275, 1, 0.1,
    [0.08, 0.35, 0.6],
    [[1, 1, 1, 0.16], [1, 1, 1, 0.07], [1, 1, 1, 0]],
    [1], 0.2, 0.05, "", "", _unit
];
