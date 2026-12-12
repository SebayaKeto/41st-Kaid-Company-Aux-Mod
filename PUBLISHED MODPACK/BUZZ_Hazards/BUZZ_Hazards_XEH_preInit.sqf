// BUZZ_Hazards pre-init
BUZZ_Hazards_registry = createHashMap;
BUZZ_Hazards_order = [];
BUZZ_Hazards_aceActions = createHashMap;

// Warning colours
BUZZ_Hazards_warningColours = [
    ["White", "#FFFFFF"], ["Red", "#FF3B30"], ["Amber", "#FF9F0A"],
    ["Yellow", "#FFD60A"], ["Blue", "#4DA3FF"], ["Green", "#34C759"]
];

// Send warning
BUZZ_Hazards_fnc_warning = compileFinal '
    if (!isServer) exitWith {["BUZZ_Hazards_warningSend", _this] call CBA_fnc_serverEvent};
    params [["_text", ""], ["_colour", 0], ["_delay", 0], ["_show", 15], ["_audience", 0], ["_pos", [0, 0, 0]], ["_radius", 500], ["_sound", true], ["_countdown", 0]];
    if (_text == "") exitWith {};
    private _until = [-1, CBA_missionTime + _countdown] select (_countdown > 0);
    [{
        params ["_text", "_colour", "_show", "_audience", "_pos", "_radius", "_sound", "_until"];
        private _side = [sideUnknown, west, east, independent, civilian] select (_audience min 4);
        private _to = allPlayers select {
            switch (_audience) do {
                case 0: {true};
                case 5: {_x distance2D _pos <= _radius};
                default {side group _x == _side};
            }
        };
        if (_to isNotEqualTo []) then {["BUZZ_Hazards_warningShow", [_text, _colour, _show, _sound, _until], _to] call CBA_fnc_targetEvent};
    }, [_text, _colour, _show, _audience, _pos, _radius, _sound, _until], _delay max 0] call CBA_fnc_waitAndExecute;
';

// Eden warning module
BUZZ_Hazards_fnc_warningModule = compileFinal '
    params [["_logic", objNull], "", ["_activated", true]];
    if (!isServer || {!_activated} || {isNull _logic}) exitWith {};
    [
        _logic getVariable ["Text", ""],
        _logic getVariable ["Colour", 0],
        60 * ((_logic getVariable ["Delay", 0]) max 0 min 15),
        _logic getVariable ["Show", 15],
        _logic getVariable ["Audience", 0],
        getPosATL _logic,
        _logic getVariable ["Radius", 500],
        _logic getVariable ["Sound", true]
    ] call BUZZ_Hazards_fnc_warning;
';

// Map-wide zone area
BUZZ_Hazards_fnc_mapArea = compileFinal '[[[worldSize / 2, worldSize / 2, 0], worldSize * 0.75, worldSize * 0.75, 0, false, -1]]';

// Zone delay and duration
BUZZ_Hazards_fnc_scheduleZone = compileFinal '
    params ["_zone", "_hazard", ["_delay", 0], ["_duration", 0], ["_delete", false]];
    if (!isServer || {isNull _zone}) exitWith {};
    private _def = [_hazard] call BUZZ_Hazards_fnc_def;
    if (count _def == 0) exitWith {};
    private _p = _def get "prefix";
    private _start = CBA_missionTime + (_delay max 0);
    private _gen = (_zone getVariable ["BUZZ_Hazards_schedGen", 0]) + 1;
    _zone setVariable ["BUZZ_Hazards_schedGen", _gen];
    _zone setVariable [_p + "_startAt", _start, true];
    _zone setVariable [_p + "_endAt", [-1, _start + _duration] select (_duration > 0), true];
    if (_delay > 0 || {_gen > 1}) then {[_zone, _delay <= 0, _hazard] call BUZZ_Hazards_fnc_setZoneActive};
    if (_delay > 0) then {
        [{
            params ["_zone", "_hazard", "_gen"];
            if (!isNull _zone && {(_zone getVariable ["BUZZ_Hazards_schedGen", 0]) == _gen}) then {[_zone, true, _hazard] call BUZZ_Hazards_fnc_setZoneActive};
        }, [_zone, _hazard, _gen], _delay] call CBA_fnc_waitAndExecute;
    };
    if (_duration > 0) then {
        [{
            params ["_zone", "_hazard", "_delete", "_gen"];
            if (isNull _zone || {(_zone getVariable ["BUZZ_Hazards_schedGen", 0]) != _gen}) exitWith {};
            if (_delete) then {deleteVehicle _zone} else {[_zone, false, _hazard] call BUZZ_Hazards_fnc_setZoneActive};
        }, [_zone, _hazard, _delete, _gen], (_delay max 0) + _duration] call CBA_fnc_waitAndExecute;
    };
';

// Time to full
BUZZ_Hazards_fnc_timeToFull = compileFinal '
    params [["_unit", objNull], ["_hazard", ""]];
    private _def = [_hazard] call BUZZ_Hazards_fnc_def;
    if (isNull _unit || {count _def == 0}) exitWith {-1};
    (_unit getVariable [(_def get "prefix") + "_trend", [0, 0, 0]]) params ["_dose", "_rate", "_t"];
    if (_rate <= 0) exitWith {-1};
    (100 - ((_dose + _rate * (CBA_missionTime - _t)) min 100)) / _rate
';

// Time to full text
BUZZ_Hazards_fnc_formatTimeToFull = compileFinal '
    params [["_unit", objNull], ["_hazard", ""]];
    private _secs = [_unit, _hazard] call BUZZ_Hazards_fnc_timeToFull;
    if (_secs == 0) exitWith {"at 100%"};
    if (_secs > 0) exitWith {
        private _s = round _secs;
        if (_s >= 3600) then {"100% in 60m+"} else {"100% in " + format ["%1m %2s", floor (_s / 60), _s mod 60]}
    };
    private _def = [_hazard] call BUZZ_Hazards_fnc_def;
    if (isNull _unit || {count _def == 0}) exitWith {""};
    private _rate = (_unit getVariable [(_def get "prefix") + "_trend", [0, 0, 0]]) select 1;
    ["steady", "recovering"] select (_rate < 0)
';

// Zeus overlay: area shape
BUZZ_Hazards_fnc_overlayShape = compileFinal '
    params ["_s"];
    private _out = [];
    if (_s isEqualType "") then {
        if (markerShape _s != "") then {
            (markerSize _s) params ["_a", "_b"];
            _out = [markerPos _s, _a, _b, markerDir _s, markerShape _s == "RECTANGLE"];
        };
    };
    if (_s isEqualType objNull && {!isNull _s}) then {
        private _ta = if (_s isKindOf "EmptyDetector") then {triggerArea _s} else {_s getVariable ["objectArea", []]};
        if (count _ta >= 2) then {
            _ta params ["_a", "_b", ["_ang", getDir _s], ["_rect", false]];
            _out = [getPosATL _s, _a, _b, _ang, _rect];
        };
    };
    if (_s isEqualType [] && {count _s >= 3}) then {
        _s params ["_c", "_a", "_b", ["_ang", 0], ["_rect", false]];
        if (_c isEqualType objNull) then {_c = getPosATL _c};
        if (_c isEqualType "") then {_c = markerPos _c};
        _out = [_c, _a, _b, _ang, _rect];
    };
    _out
';

// Zeus overlay: outline points
BUZZ_Hazards_fnc_overlayPoints = compileFinal '
    params ["_c", "_a", "_b", "_ang", "_rect"];
    private _local = [];
    if (_rect) then {
        private _corners = [[-_a, -_b, 0], [_a, -_b, 0], [_a, _b, 0], [-_a, _b, 0], [-_a, -_b, 0]];
        for "_i" from 0 to 3 do {
            private _p1 = _corners select _i;
            private _p2 = _corners select (_i + 1);
            private _n = (ceil ((_p1 vectorDistance _p2) / 20)) max 1 min 60;
            for "_j" from 0 to (_n - 1) do {_local pushBack (_p1 vectorAdd ((_p2 vectorDiff _p1) vectorMultiply (_j / _n)))};
        };
        _local pushBack (_corners select 0);
    } else {
        private _n = (ceil (pi * (_a + _b) / 20)) max 24 min 180;
        for "_i" from 0 to _n do {
            private _t = 360 * _i / _n;
            _local pushBack [_a * sin _t, _b * cos _t, 0];
        };
    };
    private _cs = cos _ang;
    private _sn = sin _ang;
    _local apply {
        [(_c select 0) + (_x select 0) * _cs + (_x select 1) * _sn, (_c select 1) - (_x select 0) * _sn + (_x select 1) * _cs, 0.5]
    }
';

// Zeus overlay: build
BUZZ_Hazards_fnc_overlayBuild = compileFinal '
    private _cache = missionNamespace getVariable ["BUZZ_Hazards_overlayCache", createHashMap];
    BUZZ_Hazards_overlayCache = _cache;
    private _now = CBA_missionTime;
    private _mins = {format ["%1m", ceil ((_this max 0) / 60)]};
    private _out = [];
    private _defs = BUZZ_Hazards_order apply {BUZZ_Hazards_registry get _x};
    if (!isNil "BUZZ_Radiation_zones") then {_defs pushBack BUZZ_Hazards_radiationOverlay};
    {
        private _def = _x;
        private _p = _def get "prefix";
        private _name = _def get "name";
        private _tiers = _def get "tiers";
        private _zeus = _def getOrDefault ["zeus", createHashMap];
        private _on = if ("isOn" in _def) then {call (_def get "isOn")} else {[_def] call BUZZ_Hazards_fnc_isOn};
        private _activeList = missionNamespace getVariable [_p + "_activeZones", []];
        {
            private _zone = _x;
            if (isNull _zone) then {continue};
            private _tier = _zone getVariable [_p + "_tier", 0];
            private _areas = _zone getVariable [_p + "_areas", []];

            // Outline cache
            private _key = hashValue _zone;
            private _hit = _cache getOrDefault [_key, []];
            private _geom = if (_hit isNotEqualTo [] && {(_hit select 0) isEqualTo _areas}) then {_hit select 1} else {
                private _g = (_areas apply {[_x] call BUZZ_Hazards_fnc_overlayShape}) select {_x isNotEqualTo []};
                _g = _g apply {_x + [_x call BUZZ_Hazards_fnc_overlayPoints]};
                _cache set [_key, [+_areas, _g]];
                _g
            };
            private _mapWide = (_zone getVariable [_p + "_mapWide", false]) || {(_geom findIf {((_x select 1) max (_x select 2)) > 3000}) > -1};

            // Label
            private _tierName = switch (true) do {
                case (_tier == -2): {_zeus getOrDefault ["safeLabel", ""]};
                case (_tier == -1): {_zeus getOrDefault ["deconLabel", ""]};
                case (_tiers isNotEqualTo []): {(_tiers select ((_tier max 0) min (count _tiers - 1))) getOrDefault ["name", ""]};
                default {""};
            };
            if (_tierName == "" && {_tier < 0}) then {_tierName = ["Decontamination", "Safe"] select (_tier == -2)};
            private _text = if (_tierName == "" || {_tierName == _name}) then {_name} else {format ["%1: %2", _name, _tierName]};
            if (_mapWide) then {_text = _text + " (map-wide)"};
            private _live = _on && {_zone in _activeList};
            private _start = _zone getVariable [_p + "_startAt", -1];
            private _end = _zone getVariable [_p + "_endAt", -1];
            _text = _text + (switch (true) do {
                case (!_on): {" - hazard off"};
                case (_start > _now): {" - starts in " + ((_start - _now) call _mins)};
                case (!_live): {" - inactive"};
                case (_end > _now): {" - ends in " + ((_end - _now) call _mins)};
                default {""};
            });

            // Colour
            private _col = switch (true) do {
                case (_tier == -2): {[0.2, 0.9, 0.3, 1]};
                case (_tier == -1): {[0.3, 0.6, 1, 1]};
                case (_tiers isEqualTo []): {[1, 0.6, 0.1, 1]};
                default {+((_tiers select ((_tier max 0) min (count _tiers - 1))) getOrDefault ["radarColor", [1, 0.6, 0.1, 1]])};
            };
            if (!_live) then {_col set [3, 0.4]};

            private _pos = if (_mapWide || {_geom isEqualTo []}) then {getPosATL _zone} else {(_geom select 0) select 0};
            private _reach = if (_mapWide || {_geom isEqualTo []}) then {0} else {selectMax (_geom apply {(_x select 1) max (_x select 2)})};
            _out pushBack [[_pos select 0, _pos select 1, 0], _reach, _text, _col, [_geom, []] select _mapWide];
        } forEach (missionNamespace getVariable [_p + "_zones", []]);
    } forEach _defs;
    BUZZ_Hazards_overlay = _out;
';

// Zeus overlay: radiation zones
BUZZ_Hazards_radiationOverlay = createHashMapFromArray [
    ["prefix", "BUZZ_Radiation"], ["name", "Radiation"],
    ["tiers", [
        createHashMapFromArray [["name", "Background"], ["radarColor", [0.9, 0.8, 0.2, 1]]],
        createHashMapFromArray [["name", "Dangerous"], ["radarColor", [0.85, 0.5, 0, 1]]],
        createHashMapFromArray [["name", "Lethal"], ["radarColor", [0.85, 0.1, 0.1, 1]]]
    ]],
    ["zeus", createHashMapFromArray [["deconLabel", "Decontamination"], ["safeLabel", "Safe"]]],
    ["isOn", {(missionNamespace getVariable ["BUZZ_Radiation_enabled", true]) && {!(missionNamespace getVariable ["BUZZ_Hazards_off_radiation", false])}}]
];

// Zeus zone editing
BUZZ_Hazards_fnc_zoneDoubleClick = compileFinal '
    params ["", "_obj"];
    if (isNull _obj) exitWith {};
    private _id = _obj getVariable ["BUZZ_Hazards_hazard", ""];
    private _def = [_id] call BUZZ_Hazards_fnc_def;
    private _open = switch (true) do {
        case (count _def > 0 && {!isNil {_obj getVariable ((_def get "prefix") + "_radius")}}): {[[getPosASL _obj, objNull, _id, _obj], BUZZ_Hazards_fnc_zeusZone]};
        case (!isNil {_obj getVariable "BUZZ_Radiation_radius"} && {!isNil "BUZZ_Radiation_fnc_zeusZone"}): {[[getPosASL _obj, objNull, _obj], BUZZ_Radiation_fnc_zeusZone]};
        default {[]};
    };
    if (_open isEqualTo []) exitWith {};
    [
        {(allDisplays findIf {!(_x in (_this select 0))}) > -1},
        {
            params ["_before", "_open"];
            {_x closeDisplay 2} forEach (allDisplays select {!(_x in _before)});
            [{(_this select 0) call (_this select 1)}, _open] call CBA_fnc_execNextFrame;
        },
        [allDisplays, _open], 1,
        {[{(_this select 0) call (_this select 1)}, _this select 1] call CBA_fnc_execNextFrame}
    ] call CBA_fnc_waitUntilAndExecute;
';

// Zeus overlay: 3D
BUZZ_Hazards_fnc_overlayDraw3D = compileFinal '
    private _cam = positionCameraToWorld [0, 0, 0];
    {
        _x params ["_pos", "_reach", "_text", "_col", "_geom"];
        if (((_cam distance2D _pos) - _reach) > 3000) then {continue};
        {
            private _pts = _x select 5;
            for "_i" from 0 to (count _pts - 2) do {drawLine3D [_pts select _i, _pts select (_i + 1), _col]};
        } forEach _geom;
        drawIcon3D ["", _col, _pos vectorAdd [0, 0, 3], 0, 0, 0, _text, 2, 0.04, "PuristaMedium", "center"];
    } forEach (missionNamespace getVariable ["BUZZ_Hazards_overlay", []]);
';

// Zeus overlay: map
BUZZ_Hazards_fnc_overlayDrawMap = compileFinal '
    params ["_map"];
    {
        _x params ["_pos", "", "_text", "_col", "_geom"];
        {
            _x params ["_c", "_a", "_b", "_ang", "_rect"];
            if (_rect) then {_map drawRectangle [_c, _a, _b, _ang, _col, ""]} else {_map drawEllipse [_c, _a, _b, _ang, _col, ""]};
        } forEach _geom;
        _map drawIcon ["#(argb,8,8,3)color(0,0,0,0)", _col, _pos, 1, 1, 0, _text, 1, 0.045, "PuristaMedium", "center"];
    } forEach (missionNamespace getVariable ["BUZZ_Hazards_overlay", []]);
';
