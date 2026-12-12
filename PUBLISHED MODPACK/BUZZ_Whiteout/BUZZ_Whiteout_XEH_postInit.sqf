// BUZZ_Whiteout post-init
if (hasInterface) then {
    [{call BUZZ_Whiteout_fnc_clientTick}, 1] call CBA_fnc_addPerFrameHandler;
    [{call BUZZ_Whiteout_fnc_fastTick}, 0.1] call CBA_fnc_addPerFrameHandler;
    [{call BUZZ_Whiteout_fnc_iceSlide}, 0] call CBA_fnc_addPerFrameHandler;

    // Put out campfire
    if (!isNil "ace_interact_menu_fnc_createAction") then {
        private _act = [
            "BUZZ_Whiteout_PutOut", "Put Out Campfire", "",
            {[_target] call BUZZ_Whiteout_fnc_putOutFire},
            {_target getVariable ["BUZZ_Whiteout_campfire", false]}
        ] call ace_interact_menu_fnc_createAction;
        ["Campfire_burning_F", 0, [], _act] call ace_interact_menu_fnc_addActionToClass;

        // Pack up campfire
        private _pack = [
            "BUZZ_Whiteout_PackUp", "Pack Up Campfire", "",
            {
                params ["_target", "_player"];
                [5, [_target, _player], {
                    ["BUZZ_Whiteout_firePacked", _this select 0] call CBA_fnc_serverEvent;
                }, {}, "Packing up campfire...", {
                    (_this select 0) params ["_fire", "_unit"];
                    _fire getVariable ["BUZZ_Whiteout_campfire", false] && {[_unit, false] call BUZZ_Whiteout_fnc_canBuildFire}
                }] call ace_common_fnc_progressBar;
                _player playActionNow "Medic";
            },
            {_target getVariable ["BUZZ_Whiteout_campfire", false] && {[_player, false] call BUZZ_Whiteout_fnc_canBuildFire}}
        ] call ace_interact_menu_fnc_createAction;
        ["Campfire_burning_F", 0, [], _pack] call ace_interact_menu_fnc_addActionToClass;
    };
};

// Blizzard AI
[{call BUZZ_Whiteout_fnc_blizzardAI}, 0.25] call CBA_fnc_addPerFrameHandler;

// Blizzard storm and Zeus weather
if (isServer) then {
    [{
        private _enabled = ["blizzard"] call BUZZ_Hazards_fnc_isOn;
        private _on = _enabled && {((missionNamespace getVariable ["BUZZ_Blizzard_activeZones", []]) findIf {(_x getVariable ["BUZZ_Blizzard_tier", 0]) >= 0}) > -1};
        private _killed = !_on && {!_enabled || {time - (missionNamespace getVariable ["BUZZ_Blizzard_zoneKilledAt", -1e6]) < 12}};
        private _now = [overcast, rain, fog];
        private _prev = missionNamespace getVariable ["BUZZ_WO_weatherPrev", _now];
        BUZZ_WO_weatherPrev = _now;

        // Weather before the storm
        if (_on) then {
            if (isNil "BUZZ_WO_stormFog") then {BUZZ_WO_stormFog = fogParams};
            if (isNil "BUZZ_WO_stormWind") then {BUZZ_WO_stormWind = wind};
        };

        // Map-wide blizzard fog
        private _yield = missionNamespace getVariable ["BUZZ_Blizzard_weatherYield", false];
        private _wide = if (_on) then {(missionNamespace getVariable ["BUZZ_Blizzard_activeZones", []]) select {
            (_x getVariable ["BUZZ_Blizzard_tier", 0]) >= 0
            && {(_x getVariable ["BUZZ_Blizzard_mapWide", false]) || {((_x getVariable ["BUZZ_Blizzard_areas", []]) findIf {_x isEqualType [] && {count _x >= 3} && {((_x select 1) max (_x select 2)) > 3000}}) > -1}}
        }} else {[]};
        private _density = missionNamespace getVariable ["BUZZ_Blizzard_fog", 0.92];
        private _own = missionNamespace getVariable "BUZZ_WO_srvFog";
        if (!_yield && {_wide isNotEqualTo []} && {_density > 0}) then {
            if (isNil "_own") then {
                _own = [BUZZ_WO_stormFog, [_wide select 0, _density] call BUZZ_WO_fnc_fogLayer, false];
                BUZZ_WO_srvFog = _own;
                missionNamespace setVariable ["BUZZ_Blizzard_srvFog", true, true];
                private _start = selectMin (_wide apply {_x getVariable ["BUZZ_Blizzard_startAt", CBA_missionTime]});
                ((30 - (CBA_missionTime - _start)) max 1) setFog (_own select 1);
                BUZZ_WO_srvFogNext = time + 32;
            } else {
                private _end = selectMax (_wide apply {private _e = _x getVariable ["BUZZ_Blizzard_endAt", -1]; [1e9, _e] select (_e > 0)});
                if (_end - CBA_missionTime <= 30) exitWith {
                    if !(_own select 2) then {_own set [2, true]; ((_end - CBA_missionTime) max 1) setFog (_own select 0); BUZZ_WO_srvFogQuiet = time + 35};
                };
                // Storm extended while fading
                if (_own select 2) exitWith {
                    _own set [2, false];
                    10 setFog (_own select 1);
                    BUZZ_WO_srvFogNext = time + 12;
                };
                if (time > (missionNamespace getVariable ["BUZZ_WO_srvFogNext", 0]) && {abs (fog - _density) > 0.05}) then {
                    5 setFog (_own select 1);
                    BUZZ_WO_srvFogNext = time + 6;
                };
            };
        } else {
            if (!isNil "_own") then {
                if (!_killed && {!_yield} && {!(_own select 2)}) then {30 setFog (_own select 0); BUZZ_WO_srvFogQuiet = time + 35};
                BUZZ_WO_srvFog = nil;
                missionNamespace setVariable ["BUZZ_Blizzard_srvFog", false, true];
            };
        };

        // Weather back after the storm
        if (_on) then {BUZZ_WO_killUntil = nil};
        if (!_on && {_yield} && {!isNil "BUZZ_WO_stormWind"}) then {setWind [BUZZ_WO_stormWind select 0, BUZZ_WO_stormWind select 1, false]};
        if (!_on) then {BUZZ_WO_stormWind = nil};
        if (!_on && {!isNil "BUZZ_WO_stormFog"}) then {
            if (_killed) then {
                if (isNil "BUZZ_WO_killUntil") then {
                    5 setFog BUZZ_WO_stormFog;
                    BUZZ_WO_killUntil = time + 8;
                    BUZZ_WO_srvFogQuiet = time + 8;
                } else {
                    if (time > BUZZ_WO_killUntil) then {BUZZ_WO_stormFog = nil; BUZZ_WO_killUntil = nil};
                };
            } else {
                if (_yield) then {30 setFog BUZZ_WO_stormFog; BUZZ_WO_srvFogQuiet = time + 35};
                if (time > (missionNamespace getVariable ["BUZZ_WO_srvFogQuiet", 0])) then {BUZZ_WO_stormFog = nil; BUZZ_WO_killUntil = nil};
            };
        };

        if (!_on) exitWith {
            if (missionNamespace getVariable ["BUZZ_Blizzard_weatherYield", false]) then {missionNamespace setVariable ["BUZZ_Blizzard_weatherYield", false, true]};
            if (missionNamespace getVariable ["BUZZ_WO_wpStorm", false]) then {
                BUZZ_WO_wpStorm = false;
                missionNamespace setVariable ["BUZZ_Blizzard_wpOwned", false, true];
                al_snowstorm_om = false;
                publicVariable "al_snowstorm_om";
                if (!isNil "PHEN_fnc_ClearJIP") then {["snow"] call PHEN_fnc_ClearJIP};
            };
        };

        // Zeus weather change
        private _ownFog = !isNil {missionNamespace getVariable "BUZZ_WO_srvFog"} || {time < (missionNamespace getVariable ["BUZZ_WO_srvFogQuiet", 0])} || {hasInterface && {!isNil {missionNamespace getVariable "BUZZ_WO_fogOrig"}}};
        private _settled = time > (missionNamespace getVariable ["BUZZ_WO_wpStartedAt", -1]) + 15;
        if (_settled && {
            abs ((_now select 0) - (_prev select 0)) > 0.03
            || {abs ((_now select 1) - (_prev select 1)) > 0.1}
            || {!_ownFog && {abs ((_now select 2) - (_prev select 2)) > 0.02}}
        }) then {
            if !(missionNamespace getVariable ["BUZZ_Blizzard_weatherYield", false]) then {missionNamespace setVariable ["BUZZ_Blizzard_weatherYield", true, true]};
        };

        // Weather Plus snow storm
        if (
            !(missionNamespace getVariable ["BUZZ_WO_wpStorm", false])
            && {missionNamespace getVariable ["BUZZ_Blizzard_wpStorm", true]}
            && {!isNil "PHEN_fnc_al_snow"}
            && {!(missionNamespace getVariable ["al_snowstorm_om", false])}
        ) then {
            BUZZ_WO_wpStorm = true;
            BUZZ_WO_wpStartedAt = time;
            missionNamespace setVariable ["BUZZ_Blizzard_wpOwned", true, true];
            [true, -1, false, 0, false, false, true, false, false, false] spawn PHEN_fnc_al_snow;
        };
    }, 1] call CBA_fnc_addPerFrameHandler;
};

// Reset on respawn
["CAManBase", "Respawn", {
    params ["_unit", "_corpse"];
    if (!local _unit) exitWith {};
    {
        _x setVariable ["BUZZ_Whiteout_frozenWeapons", nil];
        _x setVariable ["BUZZWO_frozenActionID", nil];
        _x setVariable ["BUZZ_WO_animCoef", nil];
    } forEach [_unit, _corpse];
    [_unit, 1] remoteExecCall ["setAnimSpeedCoef", 0];
    if (_unit getVariable ["BUZZ_Whiteout_inCold", false]) then {_unit setVariable ["BUZZ_Whiteout_inCold", false, true]};
    if (!isNull _corpse && {_corpse getVariable ["BUZZ_Whiteout_inCold", false]}) then {_corpse setVariable ["BUZZ_Whiteout_inCold", false, true]};
}] call CBA_fnc_addClassEventHandler;

// ACE full heal
["ace_medical_treatment_fullHealLocalMod", {
    params ["_unit"];
    if (isNull _unit || {!local _unit}) exitWith {};
    [_unit, "", true] call BUZZ_Whiteout_fnc_thawWeapon;
    _unit setVariable ["BUZZ_Whiteout_wetUntil", -1, true];
    _unit setVariable ["BUZZ_WO_slipUntil", nil];
    _unit setVariable ["BUZZ_WO_animCoef", nil];
    [_unit, 1] remoteExecCall ["setAnimSpeedCoef", 0];
    if (_unit getVariable ["BUZZ_Whiteout_inCold", false]) then {_unit setVariable ["BUZZ_Whiteout_inCold", false, true]};
}] call CBA_fnc_addEventHandler;

// Frozen barrels
["CAManBase", "Fired", {_this call BUZZ_Whiteout_fnc_fired}] call CBA_fnc_addClassEventHandler;

// Campfire kit returned
["BUZZ_Whiteout_fireReturn", {
    params ["_unit", "_item"];
    [_unit, _item] call ace_common_fnc_addToInventory;
}] call CBA_fnc_addEventHandler;

// Campfires
if (isServer) then {
    ["BUZZ_Whiteout_firePacked", {
        params ["_fire", "_unit"];
        if (isNull _fire || {!(_fire getVariable ["BUZZ_Whiteout_campfire", false])}) exitWith {};
        _fire setVariable ["BUZZ_Whiteout_campfire", false, true];
        private _item = _fire getVariable ["BUZZ_Whiteout_fireKit", ""];
        deleteVehicle _fire;
        if (_item != "") then {["BUZZ_Whiteout_fireReturn", [_unit, _item], _unit] call CBA_fnc_targetEvent};
    }] call CBA_fnc_addEventHandler;
    ["BUZZ_Whiteout_fireBuilt", {
        params ["_fire"];
        if (isNull _fire) exitWith {};
        {_x addCuratorEditableObjects [[_fire], false]} forEach allCurators;
        private _minutes = missionNamespace getVariable ["BUZZ_Whiteout_fireBurnMinutes", 30];
        if (_minutes > 0) then {
            [{[_this] call BUZZ_Whiteout_fnc_putOutFire}, _fire, _minutes * 60] call CBA_fnc_waitAndExecute;
        };
    }] call CBA_fnc_addEventHandler;
};

// Engine freeze cues
["BUZZ_Whiteout_engineCue", {
    params ["_veh", "_type"];
    if (!hasInterface || {isNull _veh}) exitWith {};
    if (objectParent player == _veh) exitWith {
        if (_type == 0) then {playSound "BUZZ_Whiteout_engine_int"};
        ([["ENGINE ICING", "#9fe3ff"], ["ENGINE FROZEN", "#ff6633"], ["ENGINE THAWED", "#ffffff"]] select _type) params ["_text", "_col"];
        "BUZZ_Whiteout_engineLayer" cutText [format ["<t size='1.6' color='%1' align='center' shadow='2' font='PuristaBold'>%2</t>", _col, _text], "PLAIN DOWN", 0.25, true, true];
    };
    if (_type == 0 && {player distance _veh < 300}) then {["BUZZ_Hazards_say3D", [_veh, "BUZZ_Whiteout_engine_ext", 300]] call CBA_fnc_localEvent};
}] call CBA_fnc_addEventHandler;

// Hold frozen engines off
BUZZ_WO_frozenEngines = [];
[{
    if (BUZZ_WO_frozenEngines isEqualTo []) exitWith {};
    BUZZ_WO_frozenEngines = BUZZ_WO_frozenEngines select {
        private _mine = alive _x && {local _x};
        private _hold = _mine && {CBA_missionTime < (_x getVariable ["BUZZ_Whiteout_engineUntil", -1])};
        if (_hold) then {
            if (isEngineOn _x) then {_x engineOn false};
        } else {
            if (_mine && {alive driver _x} && {fuel _x > 0}) then {
                _x engineOn true;
                ["BUZZ_Whiteout_engineCue", [_x, 2]] call CBA_fnc_globalEvent;
            };
        };
        _hold
    };
}, 0] call CBA_fnc_addPerFrameHandler;

// Engine freezing
[{
    if !(missionNamespace getVariable ["BUZZ_Whiteout_engineOn", true]) exitWith {};
    private _V = {params ["_name", "_default"]; missionNamespace getVariable ["BUZZ_Whiteout_engine" + _name, _default]};
    private _range = {
        params ["_low", "_high"];
        _low + random ((_high - _low) max 0)
    };

    // Active zones
    private _freezing = [];
    private _shelters = [];
    {
        _x params ["_id", "_p", "_minTier"];
        if ([_id] call BUZZ_Hazards_fnc_isOn) then {
            {
                private _tier = _x getVariable [_p + "_tier", 0];
                private _areas = _x getVariable [_p + "_areas", []];
                if (_tier < 0) then {_shelters append _areas};
                if (_tier >= _minTier) then {_freezing pushBack [_areas, ((getPosASL _x) select 2) max 0]};
            } forEach ((missionNamespace getVariable [_p + "_activeZones", []]) select {!isNull _x});
        };
    } forEach [["cold", "BUZZ_Whiteout", 2], ["blizzard", "BUZZ_Blizzard", 0]];

    private _now = CBA_missionTime;
    private _height = ["Height", 1000] call _V;
    private _warn = ["Warn", 3] call _V;
    private _ai = ["AI", false] call _V;
    {
        private _veh = _x;

        // Still frozen
        if (_now < (_veh getVariable ["BUZZ_Whiteout_engineUntil", -1])) then {BUZZ_WO_frozenEngines pushBackUnique _veh; continue};

        // In a freezing zone
        private _alt = (getPosASL _veh) select 2;
        private _in = _freezing findIf {
            _x params ["_areas", "_base"];
            (_height <= 0 || {_alt <= _base + _height}) && {(_areas findIf {_veh inArea _x}) > -1}
        } > -1 && {(_shelters findIf {_veh inArea _x}) == -1};
        if (!_in) then {
            _veh setVariable ["BUZZ_WO_engineNext", nil];
            _veh setVariable ["BUZZ_WO_engineWarned", nil];
            continue;
        };
        if (!isEngineOn _veh) then {continue};
        private _crew = [driver _veh, currentPilot _veh] select {alive _x};
        if (_crew isEqualTo [] || {!_ai && {(_crew findIf {isPlayer _x}) == -1}}) then {continue};

        // Next freeze
        private _next = _veh getVariable "BUZZ_WO_engineNext";
        if (isNil "_next") then {
            _next = _now + ([["GapMin", 30] call _V, ["GapMax", 60] call _V] call _range);
            _veh setVariable ["BUZZ_WO_engineNext", _next];
        };

        // Warning
        if (_warn > 0 && {!(_veh getVariable ["BUZZ_WO_engineWarned", false])} && {_next - _now <= _warn}) then {
            _next = _now + _warn;
            _veh setVariable ["BUZZ_WO_engineNext", _next];
            _veh setVariable ["BUZZ_WO_engineWarned", true];
            ["BUZZ_Whiteout_engineCue", [_veh, 0]] call CBA_fnc_globalEvent;
        };
        if (_now < _next) then {continue};

        // Freeze
        private _until = _now + ([["Min", 3] call _V, ["Max", 10] call _V] call _range);
        _veh setVariable ["BUZZ_Whiteout_engineUntil", _until, true];
        _veh setVariable ["BUZZ_WO_engineNext", _until + ([["GapMin", 30] call _V, ["GapMax", 60] call _V] call _range)];
        _veh setVariable ["BUZZ_WO_engineWarned", nil];
        _veh engineOn false;
        BUZZ_WO_frozenEngines pushBackUnique _veh;
        ["BUZZ_Whiteout_engineCue", [_veh, 1]] call CBA_fnc_globalEvent;
    } forEach (vehicles select {
        local _x && {alive _x}
        && {_x isKindOf "Air" || {_x isKindOf "LandVehicle"}}
        && {!(_x isKindOf "StaticWeapon")} && {!(_x isKindOf "ParachuteBase")}
    });
}, 1] call CBA_fnc_addPerFrameHandler;
