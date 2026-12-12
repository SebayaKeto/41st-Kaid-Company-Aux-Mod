// BUZZ_Hazards post-init
[{call BUZZ_Hazards_fnc_tick}, 1] call CBA_fnc_addPerFrameHandler;

// Treatments
["BUZZ_Hazards_treatLocal", {
    params ["_unit", "_id", "_key", ["_medic", objNull]];
    [_unit, _id, _key, _medic] call BUZZ_Hazards_fnc_treat;
}] call CBA_fnc_addEventHandler;

// ACE full heal
["ace_medical_treatment_fullHealLocalMod", {
    params ["_unit"];

    // Remember running timers
    private _timers = [];
    {
        {
            if ((_x getOrDefault ["type", ""]) == "timed") then {
                private _until = _unit getVariable [_x get "var", -1];
                if (_until > CBA_missionTime) then {_timers pushBack [_x get "var", _until]};
            };
            if ((_x getOrDefault ["type", ""]) == "flush") then {
                private _flush = _unit getVariable [_x get "var", []];
                if (_flush isNotEqualTo []) then {_timers pushBack [_x get "var", _flush]};
            };
        } forEach ((BUZZ_Hazards_registry get _x) get "treatments");
    } forEach BUZZ_Hazards_order;
    _unit setVariable ["BUZZ_Hazards_healTimers", [CBA_missionTime, _timers]];
    {
        private _def = BUZZ_Hazards_registry get _x;
        if ([_def, "fullHealClears", true] call BUZZ_Hazards_fnc_val) then {[_unit, _def, 0] call BUZZ_Hazards_fnc_setDose};
    } forEach BUZZ_Hazards_order;
}] call CBA_fnc_addEventHandler;

// Medical items keep timers
["ace_treatmentSucceded", {
    params ["", "_patient", "", "_class"];
    private _heals = ([configFile >> "ace_medical_treatment_actions" >> _class, true] call BIS_fnc_returnParents) + [_class];
    if ("PersonalAidKit" in _heals) then {["BUZZ_Hazards_keepTimers", [_patient], _patient] call CBA_fnc_targetEvent};
}] call CBA_fnc_addEventHandler;
["BUZZ_Hazards_keepTimers", {
    params ["_unit"];
    (_unit getVariable ["BUZZ_Hazards_healTimers", [-1e6, []]]) params ["_at", "_timers"];
    _unit setVariable ["BUZZ_Hazards_healTimers", nil];
    if (!alive _unit || {CBA_missionTime - _at > 5}) exitWith {};
    {_unit setVariable [_x select 0, _x select 1, true]} forEach _timers;
}] call CBA_fnc_addEventHandler;

// Monitor direction rings
if (hasInterface) then {
    [{call BUZZ_Hazards_fnc_updateRadar}, 0.2] call CBA_fnc_addPerFrameHandler;
};

// ACE medical menu entries
if (hasInterface) then {
    ["ace_medical_gui_updateInjuryListGeneral", {_this call BUZZ_Hazards_fnc_medicalMenuEntry}] call CBA_fnc_addEventHandler;
};

// 3D sounds
["BUZZ_Hazards_say3D", {
    params ["_source", "_class", "_range", ["_pitch", 1]];
    if (isNull _source || {!hasInterface}) exitWith {};
    private _host = vehicle _source;
    private _emitter = "Land_HelipadEmpty_F" createVehicleLocal [0, 0, 0];
    _emitter attachTo [_host, if (_host == _source) then {[0, 0, 1.5]} else {[0, 0, 1]}];
    _emitter say3D [_class, _range, _pitch];
    [{deleteVehicle _this}, _emitter, 8] call CBA_fnc_waitAndExecute;
}] call CBA_fnc_addEventHandler;

// Warnings
if (isServer) then {
    ["BUZZ_Hazards_warningSend", {_this call BUZZ_Hazards_fnc_warning}] call CBA_fnc_addEventHandler;
};
["BUZZ_Hazards_warningShow", {
    params ["_text", ["_colour", 0], ["_show", 15], ["_sound", true], ["_until", -1]];
    if (!hasInterface) exitWith {};

    // ETA
    if (_until > 0) then {
        private _eta = _until - CBA_missionTime;
        _text = _text + ([format [" - ETA ~%1 min", round (_eta / 60)], " - arriving imminently"] select (_eta < 60));
    };
    private _hex = (BUZZ_Hazards_warningColours select (_colour max 0 min (count BUZZ_Hazards_warningColours - 1))) select 1;
    private _fade = ((_show + 2) / 10) max 0.3;
    private _safe = (_text splitString "<>") joinString "";
    private _lines = (_safe splitString toString [10]) joinString "<br/>";
    "BUZZ_Hazards_warningLayer" cutText [format ["<t size='2' color='%1' align='center' shadow='2' font='PuristaBold'>%2</t>", _hex, _lines], "PLAIN", _fade, true, true];
    if (_sound) then {playSound "defaultNotification"};
    BUZZ_Hazards_warningId = (missionNamespace getVariable ["BUZZ_Hazards_warningId", 0]) + 1;
    [{if (_this == BUZZ_Hazards_warningId) then {"BUZZ_Hazards_warningLayer" cutFadeOut 1}}, BUZZ_Hazards_warningId, _fade + (_show max 1)] call CBA_fnc_waitAndExecute;
}] call CBA_fnc_addEventHandler;

// Zeus-placed zones
["BUZZ_Hazards_zeusZoneAdd", {
    params ["_obj", "_id", "_tier", "_radius", ["_mapWide", false]];
    private _def = [_id] call BUZZ_Hazards_fnc_def;
    if (isNull _obj || {count _def == 0}) exitWith {};
    _obj setVariable [(_def get "prefix") + "_radius", _radius];
    _obj setVariable [(_def get "prefix") + "_mapWide", _mapWide];
    [_def, _obj, _tier, [[getPosATL _obj, _radius, _radius, 0, false, -1], call BUZZ_Hazards_fnc_mapArea select 0] select _mapWide] call BUZZ_Hazards_fnc_addZone;
}] call CBA_fnc_addEventHandler;
if (isServer) then {
    // Zone switches
    ["BUZZ_Hazards_zoneSwitch", {
        params ["_zone", "_on"];
        if (isNull _zone) exitWith {};
        private _def = [_zone getVariable ["BUZZ_Hazards_hazard", ""]] call BUZZ_Hazards_fnc_def;
        if (count _def == 0) exitWith {
            if (!isNil "BUZZ_Radiation_fnc_setZoneActive") then {[_zone, _on] call BUZZ_Radiation_fnc_setZoneActive};
        };
        private _p = _def get "prefix";
        private _id = _def get "id";
        if (_on) exitWith {
            if (_zone getVariable [_p + "_active", true]) exitWith {};
            [_zone, _id, 0, 0] call BUZZ_Hazards_fnc_scheduleZone;
            [_zone, true, _id] call BUZZ_Hazards_fnc_setZoneActive;
        };
        // Cancel start and end timers
        _zone setVariable ["BUZZ_Hazards_schedGen", (_zone getVariable ["BUZZ_Hazards_schedGen", 0]) + 1];
        _zone setVariable [_p + "_startAt", -1, true];
        _zone setVariable [_p + "_endAt", -1, true];
        [_zone, false, _id] call BUZZ_Hazards_fnc_setZoneActive;
        missionNamespace setVariable [_p + "_zoneKilledAt", time];
    }] call CBA_fnc_addEventHandler;
    ["BUZZ_Hazards_zeusZoneCreated", {
        params ["_obj", "_id", "_tier", "_radius", ["_delay", 0], ["_duration", 0], ["_mapWide", false]];
        if (isNull _obj) exitWith {};
        {_x addCuratorEditableObjects [[_obj], false]} forEach allCurators;
        if (_delay > 0 || {_duration > 0} || {!isNil {_obj getVariable "BUZZ_Hazards_schedGen"}}) then {[_obj, _id, _delay, _duration, true] call BUZZ_Hazards_fnc_scheduleZone};
        private _jip = ["BUZZ_Hazards_zeusZoneAdd", [_obj, _id, _tier, _radius, _mapWide], "BUZZ_Hazards_zone_" + netId _obj] call CBA_fnc_globalEventJIP;
        [_jip, _obj] call CBA_fnc_removeGlobalEventJIP;
    }] call CBA_fnc_addEventHandler;
};
if (hasInterface && {isClass (configFile >> "CfgPatches" >> "zen_custom_modules")}) then {
    {
        private _def = BUZZ_Hazards_registry get _x;
        private _zeus = _def getOrDefault ["zeus", createHashMap];
        if (_zeus getOrDefault ["enabled", true]) then {
            [
                _zeus getOrDefault ["category", "BUZZ " + (_def get "name")],
                _zeus getOrDefault ["name", (_def get "name") + " Zone"],
                compile format ["[_this select 0, _this select 1, '%1'] call BUZZ_Hazards_fnc_zeusZone", _x],
                _zeus getOrDefault ["icon", "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa"]
            ] call zen_custom_modules_fnc_register;
        };
    } forEach BUZZ_Hazards_order;
};

// Zeus undo tools
if (hasInterface && {isClass (configFile >> "CfgPatches" >> "zen_custom_modules")}) then {call BUZZ_Hazards_fnc_zeusTools};
["BUZZ_Hazards_resetLocal", {
    params ["_unit", ["_id", ""]];
    [_unit, _id] call BUZZ_Hazards_fnc_resetUnit;
}] call CBA_fnc_addEventHandler;

// Eden zones Zeus editable
if (isServer) then {
    [{
        private _zones = [];
        {_zones append (missionNamespace getVariable [((BUZZ_Hazards_registry get _x) get "prefix") + "_zones", []])} forEach BUZZ_Hazards_order;
        _zones = _zones select {!isNull _x};
        {_x addCuratorEditableObjects [_zones, false]} forEach allCurators;
    }, [], 3] call CBA_fnc_waitAndExecute;
};

// Zeus zone overlay
if (hasInterface) then {
    [{
        private _disp = findDisplay 312;
        if (isNull _disp) exitWith {
            if (!isNil "BUZZ_Hazards_overlayEH") then {
                removeMissionEventHandler ["Draw3D", BUZZ_Hazards_overlayEH];
                BUZZ_Hazards_overlayEH = nil;
                BUZZ_Hazards_overlay = nil;
                BUZZ_Hazards_overlayCache = nil;
            };
        };
        if (isNil "BUZZ_Hazards_overlayEH") then {
            BUZZ_Hazards_overlayEH = addMissionEventHandler ["Draw3D", {call BUZZ_Hazards_fnc_overlayDraw3D}];
            BUZZ_Hazards_overlayNext = 0;
        };
        if (isNil {_disp getVariable "BUZZ_Hazards_mapEH"}) then {
            _disp setVariable ["BUZZ_Hazards_mapEH", (_disp displayCtrl 50) ctrlAddEventHandler ["Draw", {_this call BUZZ_Hazards_fnc_overlayDrawMap}]];
        };

        // Zone double-click
        private _cur = getAssignedCuratorLogic player;
        if (!isNull _cur && {isNil {_cur getVariable "BUZZ_Hazards_dblEH"}}) then {
            _cur setVariable ["BUZZ_Hazards_dblEH", _cur addEventHandler ["CuratorObjectDoubleClicked", {_this call BUZZ_Hazards_fnc_zoneDoubleClick}]];
        };
        if (diag_tickTime >= BUZZ_Hazards_overlayNext) then {
            BUZZ_Hazards_overlayNext = diag_tickTime + 1;
            call BUZZ_Hazards_fnc_overlayBuild;
        };
    }, 0.25] call CBA_fnc_addPerFrameHandler;
};

// Reset on respawn
["CAManBase", "Respawn", {
    params ["_unit"];
    if (!local _unit) exitWith {};
    [_unit] call BUZZ_Hazards_fnc_resetUnit;
}] call CBA_fnc_addClassEventHandler;

// Clear meters on death
["CAManBase", "Killed", {
    params ["_unit"];
    if (!local _unit) exitWith {};
    {
        private _def = BUZZ_Hazards_registry get _x;
        {
            if ((_x getOrDefault ["type", ""]) == "flush") then {_unit setVariable [_x get "var", nil, true]};
        } forEach (_def get "treatments");
        [_unit, _def, 0] call BUZZ_Hazards_fnc_setDose;
    } forEach BUZZ_Hazards_order;
}] call CBA_fnc_addClassEventHandler;

// Remote setDose
["BUZZ_Hazards_setDoseLocal", {
    params ["_unit", "_id", "_dose", ["_sickRate", -1], ["_clear", true]];
    [_unit, _id, _dose, _sickRate, _clear] call BUZZ_Hazards_fnc_setDose;
}] call CBA_fnc_addEventHandler;

// Reset on join
if (hasInterface && {isMultiplayer}) then {
    [{!isNull player}, {[player] call BUZZ_Hazards_fnc_resetUnit}] call CBA_fnc_waitUntilAndExecute;
};

// Hazard postInit hooks
{
    private _def = BUZZ_Hazards_registry get _x;
    if ("onPostInit" in _def) then {[_def] call (_def get "onPostInit")};
} forEach BUZZ_Hazards_order;
