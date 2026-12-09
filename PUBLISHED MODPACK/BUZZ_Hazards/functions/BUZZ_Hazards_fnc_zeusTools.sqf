// Zeus tools
BUZZ_Hazards_fnc_zeusMsg = {
    if (!isNil "zen_common_fnc_showMessage") then {[_this] call zen_common_fnc_showMessage} else {systemChat _this};
};
private _icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\defend_ca.paa";

["BUZZ Hazards", "Toggle Zone On/Off", {
    params ["_pos", "_obj"];
    private _id = if (isNull _obj) then {""} else {_obj getVariable ["BUZZ_Hazards_hazard", ""]};
    private _def = [_id] call BUZZ_Hazards_fnc_def;
    if (count _def == 0) exitWith {"Place this on a hazard zone (a Zeus zone or an Eden zone module)." call BUZZ_Hazards_fnc_zeusMsg};
    private _active = !(_obj getVariable [(_def get "prefix") + "_active", true]);
    [_obj, _active] call BUZZ_Hazards_fnc_setZoneActive;
    format ["%1 zone switched %2", _def get "name", ["OFF", "ON"] select _active] call BUZZ_Hazards_fnc_zeusMsg;
}, _icon] call zen_custom_modules_fnc_register;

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
{
    private _def = BUZZ_Hazards_registry get _x;
    ["BUZZ Hazards", format ["Switch %1 Off/On", _def get "name"], compile format ['
        private _var = "BUZZ_Hazards_off_%1";
        private _off = !(missionNamespace getVariable [_var, false]);
        missionNamespace setVariable [_var, _off, true];
        ("%2 switched " + (["ON", "OFF"] select _off) + " for everyone") call BUZZ_Hazards_fnc_zeusMsg;
    ', _x, _def get "name"], _icon] call zen_custom_modules_fnc_register;
} forEach BUZZ_Hazards_order;
