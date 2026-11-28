// P26z27 A/B probe (Aux Updater, 28 Nov 2026): the P27Probe cases + Zeus opened on purpose (works on P26z26 too; Bees-only lines log false/nil there). No input needed. Logs P27PROBE lines to the client RPT, then "P27PROBE done".
// Bacta (merged rule): case1 bleeding+down -> false; case2 bandaged+down, dose 0 -> true; case4 same but dose 60 (> limit 25) -> false;
// then dose 0 + the real treatment -> full heal. case3 bandaged+awake -> true. Radiation: dose on a unit clears when it dies (death-loop fix).
// Gozanti: class exists, spawns in the air, has a crew-able driver seat; no script error.
[] spawn {
    waitUntil {!isNull player && {alive player} && {time > 5}};
    sleep 10;
    private _cfg = configFile >> "ACE_medical_treatment_actions" >> "FST_Bacta_Tank";
    diag_log text format ["P27PROBE cfg condition=%1 | locations num=%2 | src=%3 | pakMaxDose=%4 | radiation enabled=%5",
        getText (_cfg >> "condition"), getNumber (_cfg >> "treatmentLocations"), configSourceAddonList _cfg,
        missionNamespace getVariable ["BUZZ_Radiation_pakMaxDose", "nil"], missionNamespace getVariable ["BUZZ_Radiation_enabled", "nil"]];
    diag_log text format ["P27PROBE patches BUZZ_Radiation_Compat_FSTMedical=%1 FST_Gozanti_WIP=%2 PAK condition=%3",
        isClass (configFile >> "CfgPatches" >> "BUZZ_Radiation_Compat_FSTMedical"), isClass (configFile >> "CfgPatches" >> "FST_Gozanti_WIP"),
        getText (configFile >> "ACE_medical_treatment_actions" >> "PersonalAidKit" >> "condition")];

    player setVariable ["ace_medical_medicClass", 2, true];
    removeBackpack player; player addBackpack "B_Carryall_mcamo";
    for "_k" from 1 to 3 do {player addItemToBackpack "FST_Bacta_Tank"};
    private _wc = {private _n = 0; {_n = _n + count _y} forEach (_u getVariable ["ace_medical_openWounds", createHashMap]); {_n = _n + count _y} forEach (_u getVariable ["ace_medical_bandagedWounds", createHashMap]); _n};
    private _grp = createGroup [west, true];
    private _u = _grp createUnit ["B_Soldier_F", player modelToWorld [0, 1.5, 0], [], 0, "CAN_COLLIDE"];
    {_u disableAI _x} forEach ["MOVE", "PATH", "FSM", "AUTOTARGET", "TARGET"];
    sleep 2;
    [_u, 0.5, "leftleg", "bullet"] call ace_medical_fnc_addDamageToUnit;
    [_u, 0.5, "body", "bullet"] call ace_medical_fnc_addDamageToUnit;
    [_u, true] call ace_medical_fnc_setUnconscious;
    sleep 3;
    private _st = {
        format ["alive=%1 uncon=%2 bleeding=%3 blood=%4 dose=%5",
            alive _u, _u getVariable ["ACE_isUnconscious", false], _u getVariable ["ace_medical_woundBleeding", -1],
            _u getVariable ["ace_medical_bloodVolume", -1], _u getVariable ["BUZZ_Radiation_dose", -1]]
    };
    private _can = {[player, _u, "body", "FST_Bacta_Tank"] call ace_medical_treatment_fnc_canTreat};
    diag_log text format ["P27PROBE case1 bleeding | %1 | bacta canTreat=%2 (want false)", call _st, call _can];

    private _parts = ["head", "body", "leftarm", "rightarm", "leftleg", "rightleg"];
    for "_i" from 1 to 40 do {
        if ((_u getVariable ["ace_medical_woundBleeding", 0]) == 0) exitWith {};
        {[_u, _x, "FieldDressing"] call ace_medical_treatment_fnc_bandageLocal} forEach _parts;
        sleep 0.2;
    };
    sleep 2;
    // Bacta rule v2 (Miran 28 Nov "Bacta shouldnt work if youre uncon/downed"): bandaged but DOWN -> false
    diag_log text format ["P27PROBE case2 bandaged | %1 | bacta canTreat=%2 (want false: downed)", call _st, call _can];
    [_u, false] call ace_medical_fnc_setUnconscious;
    private _tw = time;
    waitUntil {sleep 1; !(_u getVariable ["ACE_isUnconscious", false]) || {time - _tw > 20}};
    sleep 1;
    diag_log text format ["P27PROBE case2b awake | %1 | bacta canTreat=%2 (want true)", call _st, call _can];
    [_u, 60] call BUZZ_Radiation_fnc_setDose;
    sleep 1;
    diag_log text format ["P27PROBE case4 dose60 | %1 | bacta canTreat=%2 (want false)", call _st, call _can];
    [_u, 0] call BUZZ_Radiation_fnc_setDose;
    sleep 1;
    private _w0 = call _wc;
    private _started = [player, _u, "body", "FST_Bacta_Tank"] call ace_medical_treatment_fnc_treatment;
    private _t0 = time;
    waitUntil {sleep 1; (((call _wc) == 0) && {(_u getVariable ["ace_medical_bloodVolume", 0]) >= 5.99}) || {time - _t0 > 90}};
    sleep 3;
    diag_log text format ["P27PROBE after started=%1 | %2 | secs=%3 | wounds %4 -> %5", _started, call _st, round (time - _t0), _w0, call _wc];

    // death-loop fix: a dosed unit that dies has its dose cleared
    [_u, 80] call BUZZ_Radiation_fnc_setDose;
    sleep 1;
    private _d0 = _u getVariable ["BUZZ_Radiation_dose", -1];
    _u setDamage 1;
    sleep 3;
    diag_log text format ["P27PROBE death dose %1 -> %2 (want 0) alive=%3", _d0, _u getVariable ["BUZZ_Radiation_dose", -1], alive _u];
    deleteVehicle _u;
    sleep 2;

    _u = _grp createUnit ["B_Soldier_F", player modelToWorld [0, 1.5, 0], [], 0, "CAN_COLLIDE"];
    {_u disableAI _x} forEach ["MOVE", "PATH", "FSM", "AUTOTARGET", "TARGET"];
    sleep 2;
    [_u, 0.3, "leftleg", "bullet"] call ace_medical_fnc_addDamageToUnit;
    sleep 2;
    if (_u getVariable ["ACE_isUnconscious", false]) then {[_u, false] call ace_medical_fnc_setUnconscious; sleep 2};
    for "_i" from 1 to 40 do {
        if ((_u getVariable ["ace_medical_woundBleeding", 0]) == 0) exitWith {};
        {[_u, _x, "FieldDressing"] call ace_medical_treatment_fnc_bandageLocal} forEach _parts;
        sleep 0.2;
    };
    sleep 2;
    diag_log text format ["P27PROBE case3 awake | %1 | bacta canTreat=%2 (want true)", call _st, call _can];
    deleteVehicle _u;

    // Gozanti WIP
    private _gc = configFile >> "CfgVehicles" >> "FST_Gozanti_WIP";
    private _g = objNull;
    if (isClass _gc) then {
        _g = createVehicle ["FST_Gozanti_WIP", player modelToWorld [0, 400, 300], [], 0, "FLY"];
        sleep 8;
    };
    diag_log text format ["P27PROBE gozanti class=%1 obj=%2 alive=%3 driverSeat=%4 weapons=%5 posZ=%6",
        isClass _gc, !isNull _g, alive _g, if (isNull _g) then {-1} else {_g emptyPositions "driver"},
        if (isNull _g) then {[]} else {weapons _g}, if (isNull _g) then {-1} else {round ((getPosATL _g) select 2)}];
    if (!isNull _g) then {deleteVehicle _g};
    sleep 2;
    // A/B (Omnibus 28 Nov): open the Zeus screen ON PURPOSE in both runs (review_boot's hook assigns Zeus), hold 15 s, close it.
    private _tz = time;
    waitUntil {sleep 1; !isNull (getAssignedCuratorLogic player) || {time - _tz > 60}};
    diag_log text format ["P27PROBE zeus assigned=%1", !isNull (getAssignedCuratorLogic player)];
    if (!isNull (getAssignedCuratorLogic player)) then {
        openCuratorInterface;
        sleep 15;
        diag_log text format ["P27PROBE zeus open=%1", !isNull (findDisplay 312)];
        (findDisplay 312) closeDisplay 2;
        sleep 5;
    };
    diag_log text "P27PROBE done";
};
