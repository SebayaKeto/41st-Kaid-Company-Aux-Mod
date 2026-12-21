// Client-side driver strafe input and motion for vehicles opted in with FST_Raider_fnc_strafe.
// Runs once per client at postInit. The driver's machine owns the vehicle, so nothing is networked.
if (!hasInterface || {isNil "CBA_fnc_addKeybind"}) exitWith {};
FST_strafeHeld=0;           // -1 left, 1 right, 0 none
FST_strafeHoldStart=0;
FST_strafeTaps=[0,0];       // last press time [left, right]
FST_strafeDash=[0,0,0];     // [direction, start, end]
FST_strafeCooldown=0;
FST_strafeActive=false;

FST_fnc_strafeDown={
    params ["_side"];
    private _veh=vehicle player;
    // Not a strafing driver: let the key through (infantry lean etc.).
    if (!(driver _veh isEqualTo player) || {(_veh getVariable ["FST_strafe",[]]) isEqualTo []}) exitWith {false};
    private _now=diag_tickTime;
    private _i=[0,1] select (_side>0);
    // Dashes only start from an upright hull (within ~45 degrees).
    if (_now-(FST_strafeTaps select _i)<0.3 && {_now>FST_strafeCooldown} && {((vectorUp _veh) select 2)>=0.7}) then {
        (_veh getVariable "FST_strafe") params ["","","_dashTime","_cooldown"];
        FST_strafeDash=[_side,_now,_now+_dashTime];
        FST_strafeCooldown=_now+_cooldown;
    };
    FST_strafeTaps set [_i,_now];
    FST_strafeHeld=_side;
    FST_strafeHoldStart=_now;
    true
};
FST_fnc_strafeUp={
    params ["_side"];
    if (FST_strafeHeld==_side) then {FST_strafeHeld=0};
    false
};
["FST Vehicles","FST_strafeLeft",["Strafe Left","Vehicle driver: hold to slide left, double-tap to dash"],{[-1] call FST_fnc_strafeDown},{[-1] call FST_fnc_strafeUp},[16,[false,false,false]]] call CBA_fnc_addKeybind;
["FST Vehicles","FST_strafeRight",["Strafe Right","Vehicle driver: hold to slide right, double-tap to dash"],{[1] call FST_fnc_strafeDown},{[1] call FST_fnc_strafeUp},[18,[false,false,false]]] call CBA_fnc_addKeybind;

addMissionEventHandler ["EachFrame",{
    private _now=diag_tickTime;
    FST_strafeDash params ["_dDir","","_dEnd"];
    private _holding=FST_strafeHeld!=0 && {_now-FST_strafeHoldStart>0.15};
    // Idle: one cheap check per frame.
    if (!_holding && {_now>_dEnd}) exitWith {
        if (FST_strafeActive) then {FST_strafeActive=false;(vehicle player) setVariable ["FST_strafeLat",0]};
    };
    private _veh=vehicle player;
    private _cfg=_veh getVariable ["FST_strafe",[]];
    if (!(driver _veh isEqualTo player) || {_cfg isEqualTo []} || {!isEngineOn _veh} || {!local _veh} || {!isNull attachedTo _veh}) exitWith {
        FST_strafeHeld=0;FST_strafeDash=[0,0,0];
    };
    // Only an upright hull (within ~45 degrees) can strafe; a held key resumes once it levels out.
    FST_strafeActive=true;
    if (((vectorUp _veh) select 2)<0.7) exitWith {_veh setVariable ["FST_strafeLat",0]};
    _cfg params ["_holdSpeed","_dashSpeed","_dashTime"];
    // Dash eases out over its duration; holding adds a steady slide. Positive is to the vehicle's right.
    private _lat=[0,FST_strafeHeld*_holdSpeed] select _holding;
    if (_now<_dEnd) then {
        private _d=_dDir*_dashSpeed*((_dEnd-_now)/_dashTime);
        if (abs _d>abs _lat) then {_lat=_d};
    };
    _veh setVariable ["FST_strafeLat",_lat];
    // On open water the hover script applies it; on land slide the hull here while it has ground contact.
    if (((_veh getVariable ["FST_waterHoverVel",[-1]]) select 0)>=diag_frameNo-1) exitWith {};
    if (!isTouchingGround _veh) exitWith {};
    (vectorDir _veh) params ["_dx","_dy"];
    private _r=vectorNormalized [_dy,-_dx,0];
    private _v=velocity _veh;
    _veh setVelocity (_v vectorAdd (_r vectorMultiply (_lat-(_v vectorDotProduct _r))));
    // Damp roll/pitch spin so ground friction can't tip the hull while it slides.
    (angularVelocity _veh) params ["_ax","_ay","_az"];
    private _k=(1-10*diag_deltaTime) max 0;
    _veh setAngularVelocity [_ax*_k,_ay*_k,_az];
}];
