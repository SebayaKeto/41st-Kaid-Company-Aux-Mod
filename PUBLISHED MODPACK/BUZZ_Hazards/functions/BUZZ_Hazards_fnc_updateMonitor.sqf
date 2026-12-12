// Update monitor
params ["_def", ["_hasDevice", false]];
private _all = (uiNamespace getVariable ["BUZZ_Hazards_monitorDisplays", []]) select {!isNull (_x select 0)};
uiNamespace setVariable ["BUZZ_Hazards_monitorDisplays", _all];
private _id = _def get "id";
private _displays = (_all select {(_x select 1) == _id}) apply {_x select 0};
if (_displays isEqualTo []) exitWith {};

(call BUZZ_Hazards_fnc_monitorColours) params ["_text", "_warn", "_error"];
private _colour = {
    switch (true) do {
        case (_this isEqualType []): {_this};
        case (_this == "warn"): {_warn};
        case (_this == "error"): {_error};
        case (_this == "good"): {[0.2, 0.85, 0.3, 1]};
        default {_text};
    }
};

private _p = _def get "prefix";
private _mon = _def get "monitor";
(player getVariable [_p + "_exposure", [-1, false, false]]) params ["_tier", "_safe", "_decon"];
private _dose = player getVariable [_p + "_dose", 0];
private _gear = player getVariable [_p + "_gear", 0];
private _unit = _mon getOrDefault ["unit", ""];

// Treatment row
private _treatKey = _mon getOrDefault ["treatmentKey", ""];
private _tIdx = (_def get "treatments") findIf {(_x get "key") == _treatKey};
private _treatLeft = if (_tIdx > -1) then {(player getVariable [((_def get "treatments") select _tIdx) get "var", -1]) - CBA_missionTime} else {-1};

private _fieldInfo = switch (true) do {
    case (_decon): {_mon getOrDefault ["decon", ["DECON", "good", 0.01]]};
    case (_safe):  {_mon getOrDefault ["safe", ["SHIELDED", "text", 0.01]]};
    case (_tier >= 0): {
        private _t = (_def get "tiers") select _tier;
        [_t getOrDefault ["fieldLabel", toUpper (_t get "name")], _t getOrDefault ["fieldColor", "warn"], _t getOrDefault ["reading", 1]]
    };
    default {_mon getOrDefault ["none", ["NOMINAL", "text", 0.002]]};
};

// Row labels
private _labels = [
    [1001, "title", toUpper (_def get "name")],
    [1011, "fieldLabel", "FIELD"],
    [1013, "doseLabel", "DOSE"],
    [1016, "gearLabel", "SUIT"],
    [1017, "treatmentLabel", ""]
];

{
    private _display = _x;
    {
        _x params ["_idc", "_key", "_default"];
        (_display displayCtrl _idc) ctrlSetText (_mon getOrDefault [_key, _default]);
    } forEach _labels;

    private _field = _x displayCtrl 1002;
    private _doseValue = _x displayCtrl 1004;
    private _bar = _x displayCtrl 1005;
    private _suit = _x displayCtrl 1006;
    private _treat = _x displayCtrl 1007;

    if (!_hasDevice) then {
        _field ctrlSetText (_mon getOrDefault ["noDevice", "NO SENSOR"]);
        _field ctrlSetTextColor _error;
    } else {
        _fieldInfo params ["_label", "_col", "_base"];
        if (_unit == "") then {
            _field ctrlSetText _label;
        } else {
            private _reading = _base * (0.9 + random 0.2);
            _field ctrlSetText format ["%1  %2 %3", _label, [_reading toFixed 3, _reading toFixed 1] select (_reading >= 10), _unit];
        };
        _field ctrlSetTextColor (_col call _colour);
    };

    // Own status rows
    if (!_hasDevice && {!(_mon getOrDefault ["ownStatusAlways", false])}) then {
        {_x ctrlSetText "-"; _x ctrlSetTextColor _text} forEach [_doseValue, _suit, _treat];
        _bar progressSetPosition 0;
    } else {
        private _doseCol = switch (true) do {
            case (_dose >= (_mon getOrDefault ["doseError", 50])): {_error};
            case (_dose >= (_mon getOrDefault ["doseWarn", 10])): {_warn};
            default {_text};
        };
        if ("doseText" in _mon) then {
            _doseValue ctrlSetText ([player, _def, _dose] call (_mon get "doseText"));
        } else {
            _doseValue ctrlSetText format ["%1 %2  %3", round _dose, "%", ([_def, _dose] call BUZZ_Hazards_fnc_describeDose) select 0];
        };
        _doseValue ctrlSetTextColor _doseCol;
        _bar progressSetPosition (if ("barCode" in _mon) then {[player, _def, _dose] call (_mon get "barCode")} else {_dose / 100});
        _bar ctrlSetTextColor _doseCol;

        _suit ctrlSetText ((_mon getOrDefault ["gearStates", ["UNSEALED", "PARTIAL", "SEALED"]]) select _gear);
        _suit ctrlSetTextColor ([_warn, _warn, _text] select _gear);

        _treat ctrlSetText (["-", [_treatLeft, "MM:SS"] call BIS_fnc_secondsToString] select (_treatLeft > 0));
        _treat ctrlSetTextColor _text;
    };
} forEach _displays;
