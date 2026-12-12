// Zeus tools
BUZZ_Hazards_fnc_zeusMsg = {
    if (!isNil "zen_common_fnc_showMessage") then {[_this] call zen_common_fnc_showMessage} else {systemChat _this};
};
private _icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\defend_ca.paa";

// Zone under the module
BUZZ_Hazards_fnc_zeusZoneAt = {
    params ["_pos", "_obj"];
    private _isZone = {
        count ([_this getVariable ["BUZZ_Hazards_hazard", ""]] call BUZZ_Hazards_fnc_def) > 0
        || {_this in (missionNamespace getVariable ["BUZZ_Radiation_zones", []])}
    };
    if (!isNull _obj && {_obj call _isZone}) exitWith {_obj};
    private _all = +(missionNamespace getVariable ["BUZZ_Radiation_zones", []]);
    {_all append (missionNamespace getVariable [((BUZZ_Hazards_registry get _x) get "prefix") + "_zones", []])} forEach BUZZ_Hazards_order;
    private _near = (_all select {!isNull _x && {_x distance2D _pos <= 50}}) apply {[_x distance2D _pos, _x]};
    if (_near isEqualTo []) exitWith {objNull};
    private _min = selectMin (_near apply {_x select 0});
    (_near select (_near findIf {(_x select 0) == _min})) select 1
};

// Zone switches
{
    _x params ["_name", "_active"];
    ["BUZZ Hazards", _name, compile format ['
        private _zone = _this call BUZZ_Hazards_fnc_zeusZoneAt;
        if (isNull _zone) exitWith {"Place this within 50 m of a hazard zone centre." call BUZZ_Hazards_fnc_zeusMsg};
        private _def = [_zone getVariable ["BUZZ_Hazards_hazard", ""]] call BUZZ_Hazards_fnc_def;
        ["BUZZ_Hazards_zoneSwitch", [_zone, %1]] call CBA_fnc_serverEvent;
        ((_def getOrDefault ["name", "Radiation"]) + " zone is now " + (["OFF", "ON"] select %1)) call BUZZ_Hazards_fnc_zeusMsg;
    ', _active], _icon] call zen_custom_modules_fnc_register;
} forEach [["Zone: ON", true], ["Zone: OFF (kill)", false]];

["BUZZ Hazards", "Reset Unit (all hazards)", {
    params ["_pos", "_obj"];
    if (isNull _obj || {!(_obj isKindOf "CAManBase")}) exitWith {"Place this on a unit." call BUZZ_Hazards_fnc_zeusMsg};
    ["BUZZ_Hazards_resetLocal", [_obj], _obj] call CBA_fnc_targetEvent;
    format ["%1: every hazard cleared", name _obj] call BUZZ_Hazards_fnc_zeusMsg;
}, _icon] call zen_custom_modules_fnc_register;

["BUZZ Hazards", "Reset Everyone (all hazards)", {
    {["BUZZ_Hazards_resetLocal", [_x], _x] call CBA_fnc_targetEvent} forEach (allUnits select {alive _x});
    "Every unit's hazards cleared" call BUZZ_Hazards_fnc_zeusMsg;
}, _icon] call zen_custom_modules_fnc_register;

// Warning message
["BUZZ Hazards", "Warning Message", {
    params ["_pos"];
    [
        "Warning Message",
        [
            ["EDIT:MULTI", "Message", ["", {}, 3]],
            ["COMBO", "Colour", [[0, 1, 2, 3, 4, 5], BUZZ_Hazards_warningColours apply {_x select 0}, 1]],
            ["SLIDER", "Delay (minutes)", [0, 15, 0, 1]],
            ["SLIDER", ["Shown for (seconds)", "Time on screen once the message has fully appeared."], [2, 30, 15, 0]],
            ["COMBO", "Who sees it", [[0, 1, 2, 3, 4, 5], ["Everyone", "BLUFOR", "OPFOR", "Independent", "Civilian", "Players within the radius"], 0]],
            ["SLIDER", "Radius (m)", [10, 5000, 500, 0]],
            ["CHECKBOX", "Alert sound", true]
        ],
        {
            params ["_values", "_pos"];
            _values params ["_text", "_colour", "_delay", "_show", "_audience", "_radius", "_sound"];
            if (_text == "") exitWith {"No message entered" call BUZZ_Hazards_fnc_zeusMsg};
            [_text, _colour, 60 * _delay, _show, _audience, ASLToAGL _pos, _radius, _sound] call BUZZ_Hazards_fnc_warning;
            (["Warning sent", format ["Warning sends in %1 min", _delay toFixed 1]] select (_delay > 0)) call BUZZ_Hazards_fnc_zeusMsg;
        },
        {},
        _pos
    ] call zen_dialog_fnc_create;
}, "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa"] call zen_custom_modules_fnc_register;

// Hazard switches
private _hazards = BUZZ_Hazards_order apply {[_x, (BUZZ_Hazards_registry get _x) get "name"]};
if (!isNil "BUZZ_Radiation_zones") then {_hazards pushBack ["radiation", "Radiation"]};
private _ids = _hazards apply {_x select 0};
{
    _x params ["_name", "_targets"];
    {
        _x params ["_suffix", "_off"];
        ["BUZZ Hazards", _name + _suffix, compile format ['
            {missionNamespace setVariable ["BUZZ_Hazards_off_" + _x, %1, true]} forEach %2;
            "%3 now %4 for everyone" call BUZZ_Hazards_fnc_zeusMsg;
        ', _off, _targets, _name, ["ON", "OFF"] select _off], _icon] call zen_custom_modules_fnc_register;
    } forEach [[": ON", false], [": OFF (kill)", true]];
} forEach ((_hazards apply {[_x select 1, [_x select 0]]}) + [["ALL HAZARDS", _ids]]);
