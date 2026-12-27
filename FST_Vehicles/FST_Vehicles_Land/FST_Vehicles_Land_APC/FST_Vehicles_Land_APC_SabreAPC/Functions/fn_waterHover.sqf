// Keeps any vehicle's lowest point above the sea surface while preserving its horizontal velocity.
// Call on every machine (e.g. from the vehicle's init event); only the vehicle's owner moves it,
// so ownership changes are handled automatically. One shared EachFrame handler serves all vehicles.
// [_vehicle, _clearance, _maxSpeed, _accel, _turnRate, _effects] call FST_Raider_fnc_waterHover;
// Disable for a vehicle with: _vehicle setVariable ["FST_waterHover",nil];
params [
    ["_vehicle",objNull,[objNull]],
    ["_clearance",0.3,[0]],  // metres between the model's lowest point and the water surface
    ["_maxSpeed",-1,[0]],    // m/s cap for player throttle on water; -1 uses the vehicle's config maxSpeed
    ["_accel",3,[0]],        // m/s^2 player throttle on water
    ["_turnRate",0.6,[0]],   // rad/s player steering on water
    ["_effects",true,[true]] // repulsor spray on the water surface (cosmetic, local to each client)
];
if (isNull _vehicle) exitWith {false};
if (_maxSpeed<0) then {
    _maxSpeed=getNumber (configOf _vehicle >> "maxSpeed")/3.6;
    if (_maxSpeed<=0) then {_maxSpeed=12};
};
(boundingBoxReal _vehicle) params ["_bbMin","_bbMax"];
private _bbMinZ=_bbMin select 2;
private _halfLen=((_bbMax select 1)-(_bbMin select 1))/2;
private _halfWid=((_bbMax select 0)-(_bbMin select 0))/2;
_vehicle setVariable ["FST_waterHover",[_bbMinZ,_clearance,_maxSpeed,_accel,_turnRate,_halfLen,_halfWid]];
if (isNil "FST_waterHoverVehicles") then {FST_waterHoverVehicles=[]};
FST_waterHoverVehicles pushBackUnique _vehicle;
// One spray emitter per vehicle per client, attached at the water line under the hull.
if (_effects && {hasInterface} && {isNull (_vehicle getVariable ["FST_waterHoverFx",objNull])}) then {
    private _ps="#particlesource" createVehicleLocal [0,0,0];
    _vehicle setVariable ["FST_waterHoverFx",_ps];
    // Vanilla HeliWater mist texture and colours, scaled down from rotor wash to hull size.
    _ps setParticleParams [
        ["\A3\data_f\ParticleEffects\Universal\Universal",16,12,13,0],"","Billboard",1,1.2,
        [0,0,0],[0,0,1],1,1.2,1,0.1,[0.4,1.2],
        [[0.7,0.8,1,0],[0.7,0.8,1,0.25],[0.7,0.8,1,0.15],[0.85,0.9,1,0]],
        [1000],0.1,0.05,"","",""
    ];
    _ps setParticleRandom [0.3,[1.5,1.5,0],[1.5,1.5,0.4],1,0.2,[0,0,0,0.05],0,0];
    _ps setParticleCircle [(((_bbMax select 0)-(_bbMin select 0)) max ((_bbMax select 1)-(_bbMin select 1)))/3,[0,0,0]];
    _ps setDropInterval 0;
    _ps attachTo [_vehicle,[0,0,_bbMinZ-_clearance]];
    [_vehicle,_ps,_bbMinZ,_clearance] spawn {
        params ["_veh","_ps","_bbMinZ","_clearance"];
        while {alive _veh && {!((_veh getVariable ["FST_waterHover",[]]) isEqualTo [])}} do {
            private _posW=getPosWorld _veh;
            private _on=false;
            // Distance first, so far-away vehicles skip the water test.
            if (((positionCameraToWorld [0,0,0]) distance _posW)<1200 && {surfaceIsWater _posW}) then {
                private _h=(_posW select 2)+_bbMinZ-(((getPosASL _veh) select 2)-((getPosASLW _veh) select 2));
                _on=_h>-0.5 && {_h<_clearance+1.5};
            };
            // Denser spray when moving.
            _ps setDropInterval ([0,[0.015,0.008] select ((speed _veh)>15)] select _on);
            uiSleep 0.2;
        };
        deleteVehicle _ps;
    };
};
if (!isNil "FST_waterHoverEH") exitWith {true};
FST_waterHoverEH=addMissionEventHandler ["EachFrame",{
    private _dt=diag_deltaTime min 0.1;
    private _prune=false;
    // Highest solid surface (object collision geometry or terrain) under a point, ignoring the vehicle, its crew
    // and anything attached to it. Rays start high so tall objects such as ship sides and piers are caught from above.
    private _fnc_top={
        params ["_p","_veh","_hi","_lo"];
        private _crew=crew _veh;
        private _hit=(lineIntersectsSurfaces [[_p select 0,_p select 1,_hi],[_p select 0,_p select 1,_lo],_veh,objNull,true,4,"GEOM","NONE"])
            select {!((_x select 3) isEqualTo _veh) && {!((_x select 2) in _crew)}};
        private _top=getTerrainHeightASL _p;
        if (_hit isNotEqualTo []) then {_top=_top max (((_hit select 0) select 0) select 2)};
        _top
    };
    {
        private _veh=_x;
        private _cfg=_veh getVariable ["FST_waterHover",[]];
        if (!alive _veh || {_cfg isEqualTo []}) then {_prune=true} else {
            // Cheapest checks first: owner only, not carried by a LAAT, over sea, and water deeper than the ground beneath.
            if (local _veh && {isNull attachedTo _veh} && {surfaceIsWater getPosWorld _veh}) then {
                private _posW=getPosWorld _veh;
                private _waterZ=((getPosASL _veh) select 2)-((getPosASLW _veh) select 2);
                private _groundZ=getTerrainHeightASL _posW;
                if (_waterZ>_groundZ) then {
                    _cfg params ["_bbMinZ","_clearance","_maxSpeed","_accel","_turnRate","_halfLen",["_halfWid",2]];
                    private _bottomZ=(_posW select 2)+_bbMinZ;
                    private _err=_clearance-(_bottomZ-_waterZ);
                    if (_err>-1) then {
                        (velocity _veh) params ["_vx","_vy","_vz"];
                        // Scripted movement bypasses physics, so after a scripted frame carry the velocity we set
                        // rather than the engine's readback.
                        (_veh getVariable ["FST_waterHoverVel",[-1]]) params ["_frame","_svx","_svy","_svz"];
                        private _wasScripted=_frame==diag_frameNo-1;
                        if (_wasScripted) then {_vx=_svx;_vy=_svy;_vz=_svz};
                        (vectorDir _veh) params ["_dx","_dy"];
                        private _fwd=vectorNormalized [_dx,_dy,0];
                        _fwd params ["_fx","_fy"];
                        // Highest solid surface (terrain or objects such as piers, platforms and ships) under the hull,
                        // across the bow, and ahead along the direction of travel.
                        private _spd=sqrt (_vx*_vx+_vy*_vy);
                        private _move=if (_spd>0.5) then {[_vx/_spd,_vy/_spd,0]} else {_fwd};
                        private _hi=_waterZ+30;
                        private _lo=_waterZ-3;
                        private _bow=_posW vectorAdd (_move vectorMultiply _halfLen);
                        private _side=[_move select 1,-(_move select 0),0] vectorMultiply _halfWid;
                        private _bowTop=([_bow,_veh,_hi,_lo] call _fnc_top) max ([_bow vectorAdd _side,_veh,_hi,_lo] call _fnc_top) max ([_bow vectorDiff _side,_veh,_hi,_lo] call _fnc_top);
                        private _groundAhead=_bowTop max ([_posW,_veh,_hi,_lo] call _fnc_top) max ([_posW vectorAdd (_move vectorMultiply (_halfLen+((_spd*0.6) min 15))),_veh,_hi,_lo] call _fnc_top);
                        // Open water: script the movement. Near ground or any object: hand back to physics so tracks, slopes and
                        // collisions behave normally and the hull can never be pushed into terrain or objects. Hysteresis stops flicker.
                        private _gap=_bottomZ-_groundAhead;
                        private _player=driver _veh isEqualTo player && {isEngineOn _veh};
                        private _thr=0;
                        private _steer=0;
                        if (_player) then {
                            _thr=((inputAction "CarForward")+(inputAction "CarFastForward")+(inputAction "CarSlowForward")-(inputAction "CarBack")) max -1 min 1;
                            _steer=((inputAction "CarRight")-(inputAction "CarLeft")) max -1 min 1;
                        };
                        if (_gap>([0.8,0.5] select _wasScripted)) then {
                            if (_player) then {
                                // Bleed sideways slip so the vehicle tracks its heading like a hull.
                                private _along=_vx*_fx+_vy*_fy;
                                private _keel=(1-2*_dt) max 0;
                                _vx=_fx*_along+(_vx-_fx*_along)*_keel+_fx*_thr*_accel*_dt;
                                _vy=_fy*_along+(_vy-_fy*_along)*_keel+_fy*_thr*_accel*_dt;
                                _spd=sqrt (_vx*_vx+_vy*_vy);
                                if (_spd>_maxSpeed) then {_vx=_vx*_maxSpeed/_spd;_vy=_vy*_maxSpeed/_spd};
                                // Driver strafe (FST_Raider_fnc_strafeKeys): set the sideways speed, positive to the right.
                                private _lat=_veh getVariable ["FST_strafeLat",0];
                                if (_lat!=0) then {
                                    private _cur=_vx*_fy-_vy*_fx;
                                    _vx=_vx+_fy*(_lat-_cur);
                                    _vy=_vy-_fx*(_lat-_cur);
                                };
                            };
                            // Ease vertical speed toward the hover height (replaces gravity and buoyancy).
                            _vz=_vz+((((_err*3) max -4) min 3)-_vz)*((5*_dt) min 1);
                            // Level the hull and apply a clockwise (right) turn.
                            private _up=vectorUp _veh;
                            private _newUp=vectorNormalized (_up vectorAdd (([0,0,1] vectorDiff _up) vectorMultiply ((3*_dt) min 1)));
                            private _turn=deg (_steer*_turnRate*_dt);
                            if (_turn!=0) then {_fwd=[_fx*(cos _turn)+_fy*(sin _turn),_fy*(cos _turn)-_fx*(sin _turn),0]};
                            private _newDir=vectorNormalized (_fwd vectorDiff (_newUp vectorMultiply (_fwd vectorDotProduct _newUp)));
                            if ((vectorMagnitude _newDir)<0.5 || {(vectorMagnitude _newUp)<0.5}) then {_newDir=vectorDir _veh;_newUp=_up};
                            private _pos=getPosASL _veh;
                            private _vel=[_vx,_vy,_vz];
                            _veh setVelocityTransformation [_pos,_pos vectorAdd (_vel vectorMultiply _dt),_vel,_vel,vectorDir _veh,_newDir,_up,_newUp,1];
                            _veh setAngularVelocity [0,0,0];
                            _veh setVariable ["FST_waterHoverVel",[diag_frameNo,_vx,_vy,_vz]];
                        } else {
                            // Shore: physics drives. Only push forward while the tracks have nothing to grip, cap the speed
                            // toward land so a bank is met gently, and lift when the hull sits too low.
                            if (_player && {!isTouchingGround _veh}) then {
                                _vx=_vx+_fx*_thr*_accel*_dt;
                                _vy=_vy+_fy*_thr*_accel*_dt;
                            };
                            _spd=sqrt (_vx*_vx+_vy*_vy);
                            if (_spd>6) then {_vx=_vx*6/_spd;_vy=_vy*6/_spd};
                            // Climbing onto a dock or platform up to 2.5 m above the hull bottom: lift the hull to the
                            // deck while the driver pushes toward it. Anything taller is met as a wall.
                            private _step=_bowTop-_bottomZ;
                            if (_thr>0 && {_bowTop>_waterZ} && {_step>-0.2} && {_step<2.5}) then {
                                _vz=_vz max (((_clearance-(_bottomZ-_bowTop))*3) min 3);
                            };
                            _veh setVelocity [_vx,_vy,_vz max ((_err*3) min 3)];
                        };
                    };
                };
            };
        };
    } forEach FST_waterHoverVehicles;
    if (_prune) then {FST_waterHoverVehicles=FST_waterHoverVehicles select {alive _x && {!((_x getVariable ["FST_waterHover",[]]) isEqualTo [])}}};
}];
true
