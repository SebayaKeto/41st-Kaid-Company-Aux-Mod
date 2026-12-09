// Move state
params ["_unit"];
if (!isNull objectParent _unit || {!isTouchingGround _unit} || {stance _unit != "STAND"}) exitWith {0};
private _anim = toLower animationState _unit;
private _v = velocity _unit;
private _speed = 3.6 * sqrt ((_v select 0) ^ 2 + (_v select 1) ^ 2);
if (_speed > 17 || {"meva" in _anim} || {"arma_alternativerun" in _anim}) exitWith {2};
[0, 1] select (_speed > 9 || {"run" in _anim})
