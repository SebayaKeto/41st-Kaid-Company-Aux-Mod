// Saber fording probe (Aux Updater, 29 Nov 2026). No input needed. SFORD lines in the client RPT, then "SFORD done".
// Each run: crewed vehicle (damage ON; only the watching player is invulnerable) drives a straight line from dry ground, through
// Suddra water of a set depth band, out onto dry ground. Terrain objects within 9 m of the line are hidden locally (isolates the water).
// PASS = reaches the far end within 60 s. Variant classes come from the test-only @KAID_FordTest mod. Logged each second: depth, hull height over ground, speed, engine, damage, fuel.
SFP_log = {diag_log text ("SFORD " + _this)};
[] spawn {waitUntil {time > 5}; while {true} do {sleep 10; diag_log text format ["SFORD fps=%1 fpsmin=%2", round diag_fps, round diag_fpsmin]}};
[] spawn {
    waitUntil {!isNull player && {alive player} && {time > 5}};
    sleep 6;
    player allowDamage false;
    {
        private _c = configFile >> "CfgVehicles" >> _x;
        format ["cfg %1 isClass=%2 maxFordingDepth=%3 canFloat=%4 waterLeakiness=%5 waterDamageEngine=%6 waterSpeedFactor=%7 dampX=%8 dampY=%9 maxSpeed=%10",
            _x, isClass _c, getNumber (_c >> "maxFordingDepth"), getNumber (_c >> "canFloat"), getNumber (_c >> "waterLeakiness"),
            getNumber (_c >> "waterDamageEngine"), getNumber (_c >> "waterSpeedFactor"), getNumber (_c >> "waterLinearDampingCoefX"),
            getNumber (_c >> "waterLinearDampingCoefY"), getNumber (_c >> "maxSpeed")] call SFP_log;
    } forEach ["FST_Saber", "FST_Recon_Saber", "FST_SuperSaber", "3AS_Saber_01_Base", "FST_Vehicle_Land_SabreAPC", "KFT_Raider_NoFloat", "KFT_Raider_Swim", "KFT_Saber_Ford2", "KFT_Saber_NoFloat", "KFT_Raider_Damp"];
    private _bands = [@@BANDS@@];
    // one crossing per band, profiled on the LIVE terrain: dry ends (first/last 24 m >= +0.1 m), max depth inside the band
    private _pick = createHashMap;
    {
        _x params ["_b", "_lo", "_hi", "_cands"];
        private _best = []; private _bestErr = 99;
        {
            _x params ["_sx", "_sy", "_ex", "_ey"];
            private _len = [_sx, _sy] distance2D [_ex, _ey]; private _n = floor (_len / 4);
            private _hs = [];
            for "_i" from 0 to _n do {private _f = _i / _n; _hs pushBack (getTerrainHeightASL [_sx + (_ex - _sx) * _f, _sy + (_ey - _sy) * _f])};
            private _md = -(selectMin _hs);
            private _dry = (((_hs select [0, 6]) findIf {_x < 0.1}) < 0) && {((_hs select [(count _hs) - 6, 6]) findIf {_x < 0.1}) < 0};
            private _err = if (_md >= _lo && _md <= _hi) then {0} else {(abs (_md - _lo)) min (abs (_md - _hi))};
            if (!_dry) then {_err = _err + 5};
            format ["profile %1 [%2,%3]->[%4,%5] len=%6 maxDepth=%7 dryEnds=%8 err=%9", _b, _sx, _sy, _ex, _ey, round _len, (round (_md * 100)) / 100, _dry, (round (_err * 100)) / 100] call SFP_log;
            if (_err < _bestErr) then {_bestErr = _err; _best = [_sx, _sy, _ex, _ey, _md, _dry]};
        } forEach _cands;
        _pick set [_b, _best];
        format ["pick %1 %2 err=%3", _b, _best, _bestErr] call SFP_log;
    } forEach _bands;
    // ---- RAD CHECK (P26z29 radiation fixes: respawn decon + full heal keeps dose) ----
    (_pick get "W2") params ["_rx", "_ry"];
    player setPosATL [_rx, _ry, 0]; sleep 2;
    private _rp = getPosATL player;
    format ["rad settings respawnDeconRadius=%1 fullHealClears=%2 enabled=%3 ttdLethal=%4", missionNamespace getVariable ["BUZZ_Radiation_respawnDeconRadius", "nil"],
        missionNamespace getVariable ["BUZZ_Radiation_fullHealClears", "nil"], missionNamespace getVariable ["BUZZ_Radiation_enabled", "nil"], missionNamespace getVariable ["BUZZ_Radiation_ttdLethal", "nil"]] call SFP_log;
    player allowDamage true;
    private _rz = "Land_HelipadEmpty_F" createVehicle _rp;
    [_rz, 2, [[_rp, 300, 300, 0, false, -1]]] call BUZZ_Radiation_fnc_addZone;
    sleep 2;
    private _dA0 = player getVariable ["BUZZ_Radiation_dose", 0]; sleep 6; private _dA1 = player getVariable ["BUZZ_Radiation_dose", 0];
    format ["rad A lethal zone, no respawn point: dose %1 -> %2 (should RISE) exposure=%3", (round (_dA0 * 10)) / 10, (round (_dA1 * 10)) / 10, player getVariable ["BUZZ_Radiation_exposure", []]] call SFP_log;
    private _mk = createMarkerLocal ["respawn_west_sfordtest", _rp];
    BUZZ_Radiation_respawnCacheTime = -100; sleep 6;
    private _dB = player getVariable ["BUZZ_Radiation_dose", 0];
    format ["rad B respawn marker here: dose %1 -> %2 (should FALL) exposure=%3", (round (_dA1 * 10)) / 10, (round (_dB * 10)) / 10, player getVariable ["BUZZ_Radiation_exposure", []]] call SFP_log;
    deleteMarkerLocal _mk; BUZZ_Radiation_respawnCacheTime = -100; sleep 4;
    private _dC0 = player getVariable ["BUZZ_Radiation_dose", 0];
    ["ace_medical_treatment_fullHealLocalMod", [player]] call CBA_fnc_localEvent; sleep 1;
    private _dC1 = player getVariable ["BUZZ_Radiation_dose", 0];
    format ["rad C full heal (Bacta path): dose %1 -> %2 (should STAY, not 0)", (round (_dC0 * 10)) / 10, (round (_dC1 * 10)) / 10] call SFP_log;
    deleteVehicle _rz; sleep 1.5; [player, 0] call BUZZ_Radiation_fnc_setDose; player allowDamage false;
    format ["rad done dose now %1", player getVariable ["BUZZ_Radiation_dose", 0]] call SFP_log;
    private _cam = "camera" camCreate (getPosATL player); _cam cameraEffect ["internal", "back"]; showCinemaBorder false;
    {
        _x params ["_b", "_cls"];
        (_pick get _b) params ["_sx", "_sy", "_ex", "_ey", "_md", "_dry"];
        private _s = [_sx, _sy, 0]; private _e = [_ex, _ey, 0];
        private _dir = _s getDir _e; private _len = _s distance2D _e;
        private _u = [sin _dir, cos _dir, 0];
        private _mid = _s vectorAdd (_u vectorMultiply (_len / 2));
        private _hid = 0;
        {
            private _rel = (getPosATL _x) vectorDiff _s; private _al = _rel vectorDotProduct _u;
            private _lat = abs (((_rel select 0) * (_u select 1)) - ((_rel select 1) * (_u select 0)));
            if (_lat < 9 && {_al > -15} && {_al < _len + 15}) then {_hid = _hid + 1};  // v6: count only, NOTHING hidden (real Suddra objects in the water)
        } forEach (nearestTerrainObjects [_mid, [], _len / 2 + 30, false, true]);
        private _side = [cos _dir, -(sin _dir), 0];
        player setPosATL (_mid vectorAdd (_side vectorMultiply 40));
        sleep 2;
        private _p0 = _s vectorAdd (_u vectorMultiply 6);
        private _v = createVehicle [_cls, _p0, [], 0, "CAN_COLLIDE"];
        _v setDir _dir; _v setPosATL [_p0 select 0, _p0 select 1, 0.3];
        createVehicleCrew _v;
        private _grp = group driver _v; _grp setBehaviour "CARELESS"; _grp setCombatMode "BLUE";
        {_x disableAI "AUTOCOMBAT"; _x disableAI "TARGET"; _x disableAI "AUTOTARGET"} forEach (crew _v);
        // v5 (16:2x): PLAYER in the commander seat orders the AI driver forward with sendSimpleCommand (as a commander pressing W):
        // no route planning, so the AI cannot steer around the water (v3/v4 waypoint + setDriveOnPath: planner avoided the water).
        private _cmdr = commander _v; if (!isNull _cmdr && {_cmdr != driver _v}) then {moveOut _cmdr; deleteVehicle _cmdr};
        player moveInCommander _v; sleep 0.5;
        if (vehicle player != _v) then {player moveInGunner _v; sleep 0.5};
        _v setEffectiveCommander player; sleep 0.3;
        _v engineOn true;
        sleep 1;
        private _wIn = -1; private _wOut = -1;
        for "_d" from 0 to _len step 2 do {if ((getTerrainHeightASL (_s vectorAdd (_u vectorMultiply _d))) < 0) then {if (_wIn < 0) then {_wIn = _d}; _wOut = _d}};
        format ["run %1 %2 start len=%3 profileDepth=%4 hidden=%5 crew=%6 driver=%7 waterFrom=%8 waterTo=%9", _b, _cls, round _len, (round (_md * 100)) / 100, _hid, count (crew _v), typeOf (driver _v), _wIn, _wOut] call SFP_log;
        _v sendSimpleCommand "FORWARD";
        private _t0 = time; private _res = "STUCK"; private _mode = format ["cmdrFWD effCmdr=%1", effectiveCommander _v == player]; private _kicked = true; private _lastAl = 0; private _lastProg = time;
        private _maxDepth = 0; private _engOffAt = -1; private _minSpdInWater = 99;
        // v10 TURN TEST (Miran: "it lost turning and movement control in the water on Suddra and just skidded")
        // phases: drive in; dry turn L 3 s / R 3 s at along 14-; then in the water (depth > 0.4) turn L 5 s / R 5 s; then straight 6 s.
        private _ph = "in"; private _phT = time; private _dryDone = false; private _sum = createHashMap;
        private _lastDir = getDir _v;
        while {time - _t0 < 75} do {
            sleep 0.5;
            private _pos = getPosASL _v; private _rel = _pos vectorDiff _s;
            private _al = [_rel select 0, _rel select 1, 0] vectorDotProduct _u;
            private _ground = getTerrainHeightASL _pos; private _wsurf = (_pos select 2) - ((getPosASLW _v) select 2);
            private _depth = (_wsurf - _ground) max 0; _maxDepth = _maxDepth max _depth;
            private _vm = velocityModelSpace _v; private _dir = getDir _v;
            private _yawRate = ((((_dir - _lastDir) + 540) % 360) - 180) / 0.5; _lastDir = _dir;
            private _slip = _vm select 0; private _fwd = _vm select 1;
            if (!(isEngineOn _v) && {_engOffAt < 0}) then {_engOffAt = round (time - _t0)};
            // phase machine
            switch (_ph) do {
                case "in": {if (!_dryDone && {_al > 14} && {_depth < 0.05}) then {_ph = "dryL"; _phT = time}; if (_dryDone && {_depth > 0.4}) then {_ph = "wetL"; _phT = time}};
                case "dryL": {if (time - _phT > 3) then {_ph = "dryR"; _phT = time}};
                case "dryR": {if (time - _phT > 3) then {_ph = "in"; _phT = time; _dryDone = true}};
                case "wetL": {if (time - _phT > 5) then {_ph = "wetR"; _phT = time}};
                case "wetR": {if (time - _phT > 5) then {_ph = "wetS"; _phT = time}};
                case "wetS": {if (time - _phT > 6) then {_ph = "end"}};
            };
            if (_ph == "end") exitWith {_res = "DONE"};
            _v sendSimpleCommand "FORWARD";
            _v sendSimpleCommand (switch (_ph select [3, 1]) do {case "L": {"LEFT"}; case "R": {"RIGHT"}; default {"STOPTURNING"}});
            if (_ph != "in") then {
                private _k = _ph; private _a = _sum getOrDefault [_k, [0, 0, 0, 0]];
                _sum set [_k, [(_a select 0) + abs _yawRate, (_a select 1) max (abs _slip), (_a select 2) + 1, (_a select 3) + abs _fwd]];
            };
            format ["t %1 %2 t=%3 ph=%4 along=%5 depth=%6 speed=%7 fwd=%8 slip=%9 yawRate=%10 engine=%11 touch=%12 rpm=%13",
                _b, _cls, (round ((time - _t0) * 10)) / 10, _ph, round _al, (round (_depth * 100)) / 100, round (speed _v), (round (_fwd * 10)) / 10,
                (round (_slip * 10)) / 10, round _yawRate, isEngineOn _v, isTouchingGround _v, round (_v getSoundController "rpm")] call SFP_log;
            _cam camSetTarget _v; _cam camSetPos ((getPosATL _v) vectorAdd [-14 * (sin _dir) + 6 * (cos _dir), -14 * (cos _dir) - 6 * (sin _dir), 7]); _cam camCommit 0.4;
            if (!alive _v) exitWith {_res = "DESTROYED"};
        };
        {
            private _a = _sum get _x;
            if (!isNil "_a") then {format ["TURN %1 %2 %3: avgYawRate=%4 deg/s maxSlip=%5 m/s avgFwd=%6 m/s samples=%7", _b, _cls, _x,
                round ((_a select 0) / ((_a select 2) max 1)), (round ((_a select 1) * 10)) / 10, (round (((_a select 3) / ((_a select 2) max 1)) * 10)) / 10, _a select 2] call SFP_log};
        } forEach ["dryL", "dryR", "wetL", "wetR", "wetS"];
        private _rel2 = (getPosASL _v) vectorDiff _s; private _alEnd = [_rel2 select 0, _rel2 select 1, 0] vectorDotProduct _u;
        format ["RESULT %1 %2 %3 time=%4 along=%5/%6 maxDepthSeen=%7 engineOffAt=%8 minSpeedInWater=%9 mode=%10 dmg=%11",
            _b, _cls, _res, round (time - _t0), round _alEnd, round _len, (round (_maxDepth * 100)) / 100, _engOffAt, round _minSpdInWater, _mode,
            (round ((damage _v) * 100)) / 100] call SFP_log;
        moveOut player; sleep 0.5;
        {if (_x != player) then {deleteVehicle _x}} forEach (crew _v); deleteVehicle _v; deleteGroup _grp;
        sleep 2;
    } forEach [@@RUNS@@];
    _cam cameraEffect ["terminate", "back"]; camDestroy _cam;
    "done" call SFP_log;
};
