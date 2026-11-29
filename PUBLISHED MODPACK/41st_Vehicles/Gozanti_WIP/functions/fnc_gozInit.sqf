// BUZZ_fnc_gozInit
params ["_veh"];

// ---- Server ----
if (isServer) then {
    _veh addEventHandler ["Killed",  { [_this select 0, "all", true] call BUZZ_fnc_gozReleaseServer; }];
    _veh addEventHandler ["Deleted", { [_this select 0, "all", true] call BUZZ_fnc_gozReleaseServer; }];
};

// ---- Searchlights ----
[_veh] call BUZZ_fnc_gozLights;
