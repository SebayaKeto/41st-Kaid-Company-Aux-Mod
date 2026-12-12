// Client tick
if (isNull player) exitWith {};
private _V = {missionNamespace getVariable _this};
private _zeus = !isNull findDisplay 312 || {!isNull (missionNamespace getVariable ["bis_fnc_moduleRemoteControl_unit", objNull])};
private _alive = alive player;
private _awake = _alive && {!(player getVariable ["ACE_isUnconscious", false])} && {lifeState player != "INCAPACITATED"};

// Cold state
private _coldOn = ["cold"] call BUZZ_Hazards_fnc_isOn;
private _tier = -1;
private _dose = 0;
if (_coldOn) then {
    (player getVariable ["BUZZ_Whiteout_exposure", [-1, false, false]]) params ["_raw", "_safe", "_decon"];
    _tier = [_raw, -1] select (_safe || _decon);
    _dose = player getVariable ["BUZZ_Whiteout_dose", 0];
};
// Blizzard state
private _bliz = _alive && {!_zeus} && {player getVariable ["BUZZ_Blizzard_in", false]} && {["blizzard"] call BUZZ_Hazards_fnc_isOn};

// Blizzard fade in and out
private _k = 1;
private _fogZone = objNull;
if (_bliz) then {
    private _best = 0;
    {
        private _zone = _x;
        if ((_zone getVariable ["BUZZ_Blizzard_tier", 0]) >= 0 && {((_zone getVariable ["BUZZ_Blizzard_areas", []]) findIf {player inArea _x}) > -1}) then {
            private _f = (((CBA_missionTime - (_zone getVariable ["BUZZ_Blizzard_startAt", -1e6])) / 30) max 0) min 1;
            private _end = _zone getVariable "BUZZ_Blizzard_endAt";
            if (!isNil "_end") then {_f = _f min ((((_end - CBA_missionTime) / 30) max 0) min 1)};
            if (isNull _fogZone || {_f > _best}) then {_fogZone = _zone};
            _best = _best max _f;
        };
    } forEach (missionNamespace getVariable ["BUZZ_Blizzard_activeZones", []]);
    _k = _best;
};

// Shivering
if (_alive && {!_zeus} && {["BUZZ_Whiteout_shake", false] call _V} && {_dose >= (["BUZZ_Whiteout_reloadFrom", 35] call _V)}) then {
    addCamShake [linearConversion [35, 100, _dose, 0.3, 2, true], 1.5, 18];
};

// Greyscale and whiteout
private _cc = missionNamespace getVariable ["BUZZ_WO_cc", -1];
private _w = if (_bliz && _awake) then {_k * (["BUZZ_Blizzard_whitewash", 0.55] call _V)} else {0};
private _g = if (_awake && {!_zeus} && {["BUZZ_Whiteout_grey", true] call _V}) then {
    linearConversion [["BUZZ_Whiteout_greyFrom", 25] call _V, 100, _dose, 0, 0.9, true]
} else {0};
private _key = [round (_w * 100), round (_g * 50)];
if (_key isNotEqualTo (missionNamespace getVariable ["BUZZ_WO_ccKey", [0, 0]])) then {
    BUZZ_WO_ccKey = _key;
    if (_cc < 0) then {
        private _prio = 1593;
        while {_cc = ppEffectCreate ["ColorCorrections", _prio]; _cc < 0} do {_prio = _prio + 1};
        _cc ppEffectEnable true;
        BUZZ_WO_cc = _cc;
    };
    _cc ppEffectAdjust [1 - 0.5 * _w, 1 - 0.3 * _w, 0, [0.42, 0.46, 0.52, _w], [1, 1, 1, 1 - _g], [0.299, 0.587, 0.114, 0]];
    _cc ppEffectCommit 3;
};

// Frozen screen edges
private _from = ["BUZZ_Whiteout_frostFrom", 50] call _V;
private _frost = if (_awake && {!_zeus} && {_coldOn} && {["BUZZ_Whiteout_frost", true] call _V} && {_dose >= _from}) then {
    linearConversion [_from, 100, _dose, 0.3, 1, true]
} else {0};
private _fd = uiNamespace getVariable ["BUZZ_Whiteout_frostDisplay", displayNull];
if (_frost > 0) then {
    if (isNull _fd) then {
        "BUZZ_Whiteout_frostLayer" cutRsc ["BUZZ_Whiteout_Frost", "PLAIN", 0, false];
        _fd = uiNamespace getVariable ["BUZZ_Whiteout_frostDisplay", displayNull];
        (_fd displayCtrl 1000) ctrlSetFade 1;
        (_fd displayCtrl 1000) ctrlCommit 0;
    };
    (_fd displayCtrl 1000) ctrlSetFade (1 - _frost);
    (_fd displayCtrl 1000) ctrlCommit 1;
} else {
    if (!isNull _fd) then {
        "BUZZ_Whiteout_frostLayer" cutText ["", "PLAIN"];
        uiNamespace setVariable ["BUZZ_Whiteout_frostDisplay", displayNull];
    };
};

// Blizzard visibility
private _orig = missionNamespace getVariable "BUZZ_WO_fogOrig";
private _yield = missionNamespace getVariable ["BUZZ_Blizzard_weatherYield", false];

// Server owns map-wide fog
if (missionNamespace getVariable ["BUZZ_Blizzard_srvFog", false]) then {
    BUZZ_WO_fogOrig = nil;
    BUZZ_WO_fogLast = nil;
    BUZZ_WO_fogRestoreUntil = -1;
} else {
if (_bliz && {!_yield}) then {
    if (isNil "_orig") then {
        BUZZ_WO_fogOrig = fogParams;
        BUZZ_WO_fogLast = nil;
        if (isServer && {isNil "BUZZ_WO_stormFog"}) then {BUZZ_WO_stormFog = fogParams};
    };

    // Zeus weather change
    private _last = missionNamespace getVariable "BUZZ_WO_fogLast";
    if (isServer && {!isNil "_last"} && {abs (fog - _last) > 0.02}) exitWith {
        missionNamespace setVariable ["BUZZ_Blizzard_weatherYield", true, true];
        BUZZ_WO_fogOrig = nil;
        BUZZ_WO_fogLast = nil;
    };

    BUZZ_WO_fogRestoreUntil = -1;
    private _density = ["BUZZ_Blizzard_fog", 0.92] call _V;
    _density = (BUZZ_WO_fogOrig select 0) + _k * ((_density - (BUZZ_WO_fogOrig select 0)) max 0);
    private _layer = if (isNull _fogZone) then {[_density, 0, 0]} else {[_fogZone, _density] call BUZZ_WO_fnc_fogLayer};
    if (
        abs (fog - _density) > ([0.05, 0.01] select (_k < 1))
        || {abs ((fogParams select 1) - (_layer select 1)) > 0.002}
        || {abs ((fogParams select 2) - (_layer select 2)) > 5}
    ) then {0 setFog _layer; BUZZ_WO_fogLast = _density} else {BUZZ_WO_fogLast = fog};
} else {
    if (_yield) exitWith {BUZZ_WO_fogOrig = nil; BUZZ_WO_fogLast = nil};
    if (!isNil "_orig") then {
        private _until = missionNamespace getVariable ["BUZZ_WO_fogRestoreUntil", -1];
        if (_until < 0) then {BUZZ_WO_fogRestoreUntil = time + 5};
        if (fogParams isNotEqualTo _orig) then {0 setFog _orig};
        if (_until >= 0 && {time > _until}) then {
            BUZZ_WO_fogOrig = nil;
            BUZZ_WO_fogRestoreUntil = -1;
        };
    };
};
};

// Blizzard weather
[_bliz, _yield] call BUZZ_Whiteout_fnc_blizzardWeather;

// Blizzard fog bank
call BUZZ_Whiteout_fnc_blizzardClouds;

// Snow
private _snow = switch (true) do {
    case (_zeus || {!_alive}): {0};
    case (_bliz): {3};
    case (_tier >= 1): {_tier};
    default {0};
};
[_snow] call BUZZ_Whiteout_fnc_snow;

// Breath
if (_coldOn && {["BUZZ_Whiteout_breath", true] call _V}) then {
    {
        if (random 1 < 0.35) then {[_x] call BUZZ_Whiteout_fnc_breath};
    } forEach (((positionCameraToWorld [0, 0, 0]) nearEntities ["CAManBase", 40]) select {
        (_x getVariable ["BUZZ_Whiteout_inCold", false]) && {isNull objectParent _x}
    });
};
