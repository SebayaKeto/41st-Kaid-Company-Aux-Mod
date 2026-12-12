// Blizzard weather
params ["_bliz", ["_yield", false]];
private _V = {missionNamespace getVariable _this};
if (_yield) then {BUZZ_WO_windOrig = nil};
private _orig = missionNamespace getVariable "BUZZ_WO_windOrig";
private _wp = missionNamespace getVariable "BUZZ_WO_hasWP";
if (isNil "_wp") then {
    _wp = isClass (configFile >> "CfgPatches" >> "PHEN_WeatherPLUS");
    BUZZ_WO_hasWP = _wp;
};

if (!_bliz) exitWith {
    if (!isNil "_orig") then {
        setWind [_orig select 0, _orig select 1, false];
        BUZZ_WO_windOrig = nil;
    };
    private _loop = missionNamespace getVariable ["BUZZ_WO_windLoop", objNull];
    if (!isNull _loop) then {deleteVehicle _loop};
    BUZZ_WO_windLoop = objNull;
    BUZZ_WO_windLoopUntil = -1;
};

// Wind
if (!_yield) then {
    if (isNil "_orig") then {
        BUZZ_WO_windOrig = wind;
        if (isServer && {isNil "BUZZ_WO_stormWind"}) then {BUZZ_WO_stormWind = wind};
        BUZZ_WO_windDir = random 360;
    };
    private _max = (["BUZZ_Blizzard_wind", 9] call _V) min 15;
    if (_max > 0) then {
        // Steady wind
        private _dir = missionNamespace getVariable ["BUZZ_WO_windDir", 0];
        private _target = [_max * sin _dir, _max * cos _dir, 0];
        if ((wind vectorDistance _target) > 3) then {setWind [_target select 0, _target select 1, true]};
    };
};

// Storm sounds
if (!_wp || {!(["BUZZ_Blizzard_sounds", true] call _V)}) exitWith {};
if ((missionNamespace getVariable ["al_snowstorm_om", false]) && {!(missionNamespace getVariable ["BUZZ_Blizzard_wpOwned", false])}) exitWith {};
private _now = time;
if (_now > (missionNamespace getVariable ["BUZZ_WO_windLoopUntil", -1])) then {
    private _old = missionNamespace getVariable ["BUZZ_WO_windLoop", objNull];
    if (!isNull _old) then {deleteVehicle _old};
    BUZZ_WO_windLoop = playSound "wind_strong";
    BUZZ_WO_windLoopUntil = _now + 60;
};
if (_now > (missionNamespace getVariable ["BUZZ_WO_gustAt", -1])) then {
    BUZZ_WO_gustAt = _now + 15 + random 30;
    playSound (selectRandom ["wind_gust_1", "wind_gust_2", "wind_gust_3", "wind_gust_4", "wind_gust_5", "wind_gust_6", "wind_gust_7"]);
};
