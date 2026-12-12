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
        private _on = (["blizzard"] call BUZZ_Hazards_fnc_isOn) && {((missionNamespace getVariable ["BUZZ_Blizzard_activeZones", []]) findIf {(_x getVariable ["BUZZ_Blizzard_tier", 0]) >= 0}) > -1};
        private _now = [overcast, rain, fog];
        private _prev = missionNamespace getVariable ["BUZZ_WO_weatherPrev", _now];
        BUZZ_WO_weatherPrev = _now;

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
                _own = [fogParams, [_density, 0, 0], false];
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
                if (time > (missionNamespace getVariable ["BUZZ_WO_srvFogNext", 0]) && {abs (fog - _density) > 0.05}) then {
                    5 setFog (_own select 1);
                    BUZZ_WO_srvFogNext = time + 6;
                };
            };
        } else {
            if (!isNil "_own") then {
                if (!_yield && {!(_own select 2)}) then {30 setFog (_own select 0); BUZZ_WO_srvFogQuiet = time + 35};
                BUZZ_WO_srvFog = nil;
                missionNamespace setVariable ["BUZZ_Blizzard_srvFog", false, true];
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
