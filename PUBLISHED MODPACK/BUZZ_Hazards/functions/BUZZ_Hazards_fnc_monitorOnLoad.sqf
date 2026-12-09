// Monitor onLoad
params ["_display", "_hazard"];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {};
private _list = (uiNamespace getVariable ["BUZZ_Hazards_monitorDisplays", []]) select {!isNull (_x select 0)};
_list pushBack [_display, _def get "id"];
uiNamespace setVariable ["BUZZ_Hazards_monitorDisplays", _list];

// Row labels
private _mon = _def get "monitor";
{
    _x params ["_idc", "_key", "_default"];
    private _ctrl = _display displayCtrl _idc;
    if (!isNull _ctrl) then {_ctrl ctrlSetText (_mon getOrDefault [_key, _default])};
} forEach [
    [1001, "title", toUpper (_def get "name")],
    [1011, "fieldLabel", "FIELD"],
    [1013, "doseLabel", "DOSE"],
    [1016, "gearLabel", "SUIT"],
    [1017, "treatmentLabel", ""]
];

[_def, [_def] call BUZZ_Hazards_fnc_playerHasDevice] call BUZZ_Hazards_fnc_updateMonitor;
call BUZZ_Hazards_fnc_updateRadar;
