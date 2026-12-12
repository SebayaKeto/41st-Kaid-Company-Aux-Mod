// Zeus zone module
params ["_posASL", "_attached", "_hazard", ["_edit", objNull]];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {};
private _p = _def get "prefix";
private _tiers = _def get "tiers";
private _zeus = _def getOrDefault ["zeus", createHashMap];
private _values = _tiers apply {_tiers find _x};
private _names = _tiers apply {_x getOrDefault ["zeusLabel", _x get "name"]};
// Zone choices
private _deconLabel = _zeus getOrDefault ["deconLabel", "Decontamination (clears dose)"];
private _safeLabel = _zeus getOrDefault ["safeLabel", "Safe (blocks all)"];
if (_deconLabel != "") then {_values pushBack -1; _names pushBack _deconLabel};
if (_safeLabel != "") then {_values pushBack -2; _names pushBack _safeLabel};

// Current settings
private _tierIdx = (_def get "defaultTier") max 0;
private _radiusNow = _zeus getOrDefault ["radius", 50];
private _delayNow = 0;
private _durationNow = 5;
if (!isNull _edit) then {
    _tierIdx = (_values find (_edit getVariable [_p + "_tier", _def get "defaultTier"])) max 0;
    _radiusNow = _edit getVariable [_p + "_radius", _radiusNow];
    private _start = _edit getVariable [_p + "_startAt", -1];
    private _end = _edit getVariable [_p + "_endAt", -1];
    _delayNow = ((_start - CBA_missionTime) max 0) / 60;
    _durationNow = [0, (_end - (_start max CBA_missionTime)) / 60] select (_end > CBA_missionTime);
};
[
    [_zeus getOrDefault ["name", (_def get "name") + " Zone"], "Edit " + (_zeus getOrDefault ["name", (_def get "name") + " Zone"])] select !isNull _edit,
    [
        ["COMBO", "Zone type", [_values, _names, _tierIdx]],
        ["SLIDER:RADIUS", ["Radius (m)", ["", "Map-wide hazards only use this for safe areas."] select (_zeus getOrDefault ["mapWide", false])], [5, 2000, _radiusNow, 0, ASLToAGL _posASL, [1, 0.6, 0.1, 0.7]]]
    ] + ([[], [
        ["SLIDER", ["Delay (minutes)", ["Time before it starts. Not used for safe areas.", "Minutes from now until it starts. Not used for safe areas."] select !isNull _edit], [0, 15, (_delayNow max 0) min 15, 1]],
        ["SLIDER", ["Duration (minutes)", ["0 = until deleted. Not used for safe areas.", "Minutes it runs once started. 0 = until deleted."] select !isNull _edit], [0, 15, (_durationNow max 0) min 15, 1]],
        ["CHECKBOX", ["Send warning", "Shown to everyone as soon as you place it, so the delay is their warning time."], isNull _edit],
        ["EDIT:MULTI", "Warning message", [_zeus getOrDefault ["warning", ""], {}, 2]],
        ["COMBO", "Warning colour", [[0, 1, 2, 3, 4, 5], BUZZ_Hazards_warningColours apply {_x select 0}, 2]]
    ]] select (_zeus getOrDefault ["timed", false])),
    {
        params ["_values", "_args"];
        _values params ["_tier", "_radius", ["_delay", 0], ["_duration", 0], ["_sendWarn", false], ["_warn", ""], ["_colour", 2]];
        _args params ["_posASL", "_id", "_mapWide", "_edit"];
        if (_tier < 0) then {_mapWide = false; _sendWarn = false; _delay = 0; _duration = 0};
        private _pos = ASLToAGL _posASL;
        private _obj = if (isNull _edit) then {createVehicle ["Land_HelipadEmpty_F", _pos, [], 0, "CAN_COLLIDE"]} else {_edit};
        ["BUZZ_Hazards_zeusZoneCreated", [_obj, _id, _tier, round _radius, 60 * _delay, 60 * _duration, _mapWide]] call CBA_fnc_serverEvent;
        if !([_id] call BUZZ_Hazards_fnc_isOn) then {"This hazard is switched OFF. Use its ON module first." call BUZZ_Hazards_fnc_zeusMsg};
        if (_sendWarn && {_warn != ""}) then {[_warn, _colour, 0, 15, 0, _pos, 0, true, 60 * _delay] call BUZZ_Hazards_fnc_warning};
    },
    {},
    [_posASL, _def get "id", _zeus getOrDefault ["mapWide", false], _edit]
] call zen_dialog_fnc_create;
