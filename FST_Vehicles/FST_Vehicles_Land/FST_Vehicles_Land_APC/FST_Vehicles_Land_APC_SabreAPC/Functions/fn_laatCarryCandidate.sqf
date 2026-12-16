// Finds the vehicle the pilot can pick up: nearest alive carryable vehicle 3-20 m below the LAAT and within
// 10 m horizontally, matched to the closest free slot. Returns [cargo, slot] or []. Cached for 0.5 s so the
// action condition (evaluated every frame) stays cheap.
params ["_laat"];
(_laat getVariable ["FST_laatCarryCache",[-1,[]]]) params ["_time","_res"];
if (diag_tickTime-_time<0.5) exitWith {_res};
_res=[];
private _cfg=[_laat] call FST_Raider_fnc_laatCarryConfig;
if !(_cfg isEqualTo []) then {
    private _slots=_cfg select 0;
    private _carry=_laat getVariable ["FST_laatCarry",[]];
    private _free=[];
    {if (isNull (_carry param [_forEachIndex,objNull])) then {_free pushBack _forEachIndex}} forEach _slots;
    if !(_free isEqualTo []) then {
        private _laatPos=getPosASL _laat;
        private _best=objNull;
        private _bestDist=1e9;
        {
            if (alive _x && {getNumber (configOf _x >> "FST_laatCarryable")==1} && {isNull attachedTo _x}
                && {isNull (_x getVariable ["FST_laatCarrier",objNull])}) then {
                private _pos=getPosASL _x;
                private _drop=(_laatPos select 2)-(_pos select 2);
                private _dist=_laatPos distance2D _pos;
                if (_drop>3 && {_drop<20} && {_dist<10} && {_dist<_bestDist}) then {_best=_x;_bestDist=_dist};
            };
        } forEach (nearestObjects [_laat,["LandVehicle"],25]);
        if (!isNull _best) then {
            // Slot nearest to where the vehicle sits relative to the LAAT.
            (_laat worldToModel (ASLToAGL getPosASL _best)) params ["_rx","_ry"];
            private _slot=_free select 0;
            private _slotDist=1e9;
            {
                (_slots select _x) params ["_sx","_sy"];
                private _d=(_sx-_rx)^2+(_sy-_ry)^2;
                if (_d<_slotDist) then {_slot=_x;_slotDist=_d};
            } forEach _free;
            _res=[_best,_slot];
        };
    };
};
_laat setVariable ["FST_laatCarryCache",[diag_tickTime,_res]];
_res
