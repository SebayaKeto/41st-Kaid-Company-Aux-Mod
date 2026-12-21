// Driver scroll action to right a flipped vehicle. Shown when the hull is tipped past ~60 degrees and it is
// nearly stopped (-5 to 5 km/h). Call on every machine (e.g. from the vehicle's init event).
// [_vehicle] call FST_Raider_fnc_unflip;   ["flip", _vehicle] performs the flip where the vehicle is local.
params [["_arg",objNull],["_vehicle",objNull]];
if (_arg isEqualType "") exitWith {
    if (isNull _vehicle || {!alive _vehicle}) exitWith {};
    if (!local _vehicle) exitWith {["flip",_vehicle] remoteExecCall ["FST_Raider_fnc_unflip",_vehicle]};
    // Keep the heading, lift clear of the ground, then settle onto the terrain slope at rest.
    private _dir=getDir _vehicle;
    private _pos=getPosATL _vehicle;
    _vehicle setVectorDirAndUp [[sin _dir,cos _dir,0],[0,0,1]];
    _vehicle setPosATL [_pos select 0,_pos select 1,((_pos select 2) max 0)+0.5];
    _vehicle setVectorUp (surfaceNormal getPosATL _vehicle);
    _vehicle setVelocity [0,0,0];
};
if (isNull _arg || {!hasInterface}) exitWith {};
_arg addAction ["<t color='#7FD4FF'>Flip vehicle upright</t>",{["flip",_this select 0] call FST_Raider_fnc_unflip},nil,7,true,true,"",
    "driver _target isEqualTo _this && {((vectorUp _target) select 2)<0.5} && {abs speed _target<5}"];
