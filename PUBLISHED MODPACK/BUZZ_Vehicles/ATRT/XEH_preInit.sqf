// ---- Keybinds ----
if (hasInterface) then {
    BUZZ_atrt_keyRidden = {
        private _a = uiNamespace getVariable ["BUZZ_jumpAtrt", objNull];
        if (alive _a && {(_a getVariable ["rider", objNull]) isEqualTo player}) then { _a } else { objNull }
    };

    BUZZ_atrt_keyNearest = {
        params ["_range"];
        if (!isNull (call BUZZ_atrt_keyRidden) || {!isNull objectParent player}) exitWith { objNull };
        private _list = (nearestObjects [player, ["BUZZ_ATRT"], _range]) select { _x != player };
        if (_list isEqualTo []) then { objNull } else { _list select 0 }
    };

    BUZZ_atrt_keyRun = {
        params ["_target", "_caller", "_title"];
        if (isNull _target) exitWith { false };
        private _ids = (actionIDs _target) select { ((_target actionParams _x) select 0) isEqualTo _title };
        if (_ids isEqualTo []) exitWith { false };
        private _id = _ids select 0;
        private _p = _target actionParams _id;
        private _cond = _p select 7;
        if (_cond != "" && {!(_caller call compile _cond)}) exitWith { false };
        private _script = _p select 1;
        if (_script isEqualType "") then {
            _script = if ((toLower _script) find ".sqf" == (count _script) - 4) then {
                compile preprocessFileLineNumbers _script
            } else {
                _script = trim _script;
                if (_script select [0, 1] == "{" && {_script select [count _script - 1] == "}"}) then {
                    _script = _script select [1, count _script - 2];
                };
                compile _script
            };
        };
        [_target, _caller, _id, _p select 2] spawn _script;
        true
    };

    [
        ["41st Aux Addon", "AT-RT"], "BUZZ_atrt_keySaddle",
        ["Saddle up", "Mount the closest AT-RT."],
        { [[5] call BUZZ_atrt_keyNearest, player, "Saddle Up"] call BUZZ_atrt_keyRun },
        {}
    ] call CBA_fnc_addKeybind;

    [
        ["41st Aux Addon", "AT-RT"], "BUZZ_atrt_keyBuckOff",
        ["Buck off", "Dismount the AT-RT you are riding."],
        {
            private _a = call BUZZ_atrt_keyRidden;
            [_a, _a, "Buck Off"] call BUZZ_atrt_keyRun
        },
        {}
    ] call CBA_fnc_addKeybind;

    [
        ["41st Aux Addon", "AT-RT"], "BUZZ_atrt_keyInventory",
        ["Open inventory", "Open the inventory of the AT-RT you are riding, or the closest one on foot."],
        {
            private _a = call BUZZ_atrt_keyRidden;
            if (isNull _a) then {
                [[6] call BUZZ_atrt_keyNearest, player, "Open ATRT Inventory"] call BUZZ_atrt_keyRun
            } else {
                [_a, _a, "Open ATRT Inventory"] call BUZZ_atrt_keyRun
            }
        },
        {}
    ] call CBA_fnc_addKeybind;

    [
        ["41st Aux Addon", "AT-RT"], "BUZZ_atrt_keyRepack",
        ["Repack", "Pack the closest AT-RT back into its crate."],
        { [[6] call BUZZ_atrt_keyNearest, player, "Repack AT-RT"] call BUZZ_atrt_keyRun },
        {}
    ] call CBA_fnc_addKeybind;

    [
        ["41st Aux Addon", "AT-RT"], "BUZZ_atrt_keyLoadLaati",
        ["Load into LAAT/i", "Load the AT-RT you are riding into the closest LAAT/i."],
        {
            private _a = call BUZZ_atrt_keyRidden;
            [_a, _a, "Load into LAAT/i"] call BUZZ_atrt_keyRun
        },
        {}
    ] call CBA_fnc_addKeybind;

    [
        ["41st Aux Addon", "AT-RT"], "BUZZ_atrt_keyDeploy",
        ["Deploy from LAAT/i", "Deploy a loaded AT-RT from a LAAT/i ramp gunner seat."],
        { [objectParent player, player, "Deploy AT-RT"] call BUZZ_atrt_keyRun },
        {}
    ] call CBA_fnc_addKeybind;

    [
        ["41st Aux Addon", "AT-RT"], "BUZZ_atrt_keyEject",
        ["Force eject", "Force your character off a stuck AT-RT."],
        {
            private _a = call BUZZ_fnc_findControlledAtrt;
            if (isNull _a) exitWith { false };
            [_a, true] spawn BUZZ_fnc_forceRelease;
            true
        },
        {},
        [14, [false, true, false]]
    ] call CBA_fnc_addKeybind;

    [
        ["41st Aux Addon", "AT-RT"], "BUZZ_atrt_keyJump",
        ["Jump", "Hold to aim the jump arc, release to jump."],
        {
            private _a = call BUZZ_atrt_keyRidden;
            if (isNull _a) exitWith { false };
            if (time >= (_a getVariable ["BUZZ_jumpCooldown", 0])) then {
                uiNamespace setVariable ["BUZZ_jumpAiming", true];
            };
            true
        },
        {
            if (!(uiNamespace getVariable ["BUZZ_jumpAiming", false])) exitWith { false };
            uiNamespace setVariable ["BUZZ_jumpAiming", false];
            private _ind = uiNamespace getVariable ["BUZZ_jumpInd", objNull];
            if (!isNull _ind) then { _ind setPosASL [0, 0, -1000]; };
            private _a = call BUZZ_atrt_keyRidden;
            if (isNull _a) exitWith { false };
            if (time < (_a getVariable ["BUZZ_jumpCooldown", 0])) exitWith { false };

            private _camPos = positionCameraToWorld [0, 0, 0];
            private _camFwd = positionCameraToWorld [0, 0, 1];
            private _dir    = _camFwd vectorDiff _camPos;

            private _vel  = [(_dir select 0) * 21, (_dir select 1) * 21, (_dir select 2) * 13.5];
            private _velH = sqrt ((_vel select 0)^2 + (_vel select 1)^2);
            if (_velH < 0.001) then {
                _vel = [0, 0, 13.5];
            } else {
                if (((_vel select 2) atan2 _velH) < 15) then {
                    _vel set [2, _velH * tan 15];
                };
            };
            _a setVelocity _vel;
            [_a, _vel] remoteExec ["setVelocity", 2];
            _a setVariable ["BUZZ_jumpCooldown", time + 15, true];
            false
        },
        [47, [false, false, false]]
    ] call CBA_fnc_addKeybind;
};
