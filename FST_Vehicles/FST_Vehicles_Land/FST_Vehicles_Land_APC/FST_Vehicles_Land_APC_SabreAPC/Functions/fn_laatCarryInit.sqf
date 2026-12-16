// Sets up the carry framework on a LAAT. Runs on every machine via Extended_Init_EventHandlers.
// Server: release everything if the LAAT is destroyed. Clients: pilot-only pick up / release actions.
params ["_laat"];
if (isNull _laat) exitWith {};
private _cfg=[_laat] call FST_Raider_fnc_laatCarryConfig;
if (_cfg isEqualTo []) exitWith {};
if (isServer) then {
    _laat addMPEventHandler ["MPKilled",{
        if (isServer) then {["releaseAll",_this select 0] call FST_Raider_fnc_laatCarryServer};
    }];
};
if (!hasInterface) exitWith {};
_cfg params ["_slots","","_names"];
_laat addAction ["<t color='#7FD4FF'>Pick up vehicle</t>",{
    params ["_target"];
    private _c=[_target] call FST_Raider_fnc_laatCarryCandidate;
    if !(_c isEqualTo []) then {
        _target setVariable ["FST_laatCarryCache",nil];
        ["attach",_target,_c select 1,_c select 0] remoteExecCall ["FST_Raider_fnc_laatCarryServer",2];
    };
},nil,6,false,true,"","driver _target isEqualTo _this && {!(([_target] call FST_Raider_fnc_laatCarryCandidate) isEqualTo [])}"];
{
    _laat addAction [format ["<t color='#FFB060'>Release vehicle (%1)</t>",_names param [_forEachIndex,str (_forEachIndex+1)]],{
        params ["_target","","","_slot"];
        ["release",_target,_slot] remoteExecCall ["FST_Raider_fnc_laatCarryServer",2];
    },_forEachIndex,5,false,true,"",format ["driver _target isEqualTo _this && {!isNull ((_target getVariable ['FST_laatCarry',[]]) param [%1,objNull])}",_forEachIndex]];
} forEach _slots;
_laat addAction ["<t color='#FF7060'>Release all vehicles</t>",{
    ["releaseAll",_this select 0] remoteExecCall ["FST_Raider_fnc_laatCarryServer",2];
},nil,4,false,true,"","driver _target isEqualTo _this && {({!isNull _x} count (_target getVariable ['FST_laatCarry',[]]))>1}"];
