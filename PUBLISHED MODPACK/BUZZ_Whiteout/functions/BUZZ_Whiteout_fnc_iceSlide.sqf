// Ice slide
private _u = player;
if (isNull _u
    || {!(_u getVariable ["BUZZ_Ice_in", false])}
    || {!alive _u}
    || {!isNull objectParent _u}
    || {!(missionNamespace getVariable ["BUZZ_Ice_slide", true])}
    || {_u getVariable ["ACE_isUnconscious", false]}
    || {!isTouchingGround _u}
    || {!(["ice"] call BUZZ_Hazards_fnc_isOn)}
) exitWith {BUZZ_WO_slideVel = [0, 0, 0]};

private _dt = diag_deltaTime min 0.1;
private _v = velocity _u;
private _own = [_v select 0, _v select 1, 0];
private _carry = missionNamespace getVariable ["BUZZ_WO_slideVel", [0, 0, 0]];
private _decel = 6.5 / ((missionNamespace getVariable ["BUZZ_Ice_slideTime", 2]) max 0.1);
private _mag = ((vectorMagnitude _carry) - _decel * _dt) max 0;
_carry = if (_mag > 0) then {(vectorNormalized _carry) vectorMultiply _mag} else {[0, 0, 0]};

// Keep sliding
if (vectorMagnitude _own < (_mag - 0.2)) then {
    private _step = _carry vectorMultiply _dt;
    private _from = (getPosASL _u) vectorAdd [0, 0, 0.6];
    private _ahead = _from vectorAdd ((vectorNormalized _carry) vectorMultiply 0.6);
    if ((lineIntersectsSurfaces [_from, _ahead, _u, objNull, true, 1]) isEqualTo []) then {
        _u setPosASL (AGLToASL ((ASLToAGL getPosASL _u) vectorAdd _step));
        BUZZ_WO_slideVel = _carry;
    } else {
        BUZZ_WO_slideVel = [0, 0, 0];
    };
} else {
    BUZZ_WO_slideVel = _own;
};
