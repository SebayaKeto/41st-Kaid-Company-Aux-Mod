// Zeus module
params ["_posASL", "_attached", ["_edit", objNull]];
private _tierIdx = 1;
private _radiusNow = 50;
if (!isNull _edit) then {
    _tierIdx = ([0, 1, 2, -1] find (_edit getVariable ["BUZZ_Radiation_tier", 1])) max 0;
    _radiusNow = _edit getVariable ["BUZZ_Radiation_radius", 50];
};
[
    ["Radiation Zone", "Edit Radiation Zone"] select !isNull _edit,
    [
        ["COMBO", "Zone type", [[0, 1, 2, -1], ["Background (30 min to death)", "Dangerous (15 min to death)", "Lethal (3 min to death)", "Decontamination (clears dose)"], _tierIdx]],
        ["SLIDER:RADIUS", "Radius (m)", [5, 2000, _radiusNow, 0, ASLToAGL _posASL, [1, 0.6, 0.1, 0.7]]]
    ],
    {
        params ["_values", "_args"];
        _values params ["_tier", "_radius"];
        _args params ["_posASL", "_edit"];
        private _obj = if (isNull _edit) then {createVehicle ["Land_HelipadEmpty_F", ASLToAGL _posASL, [], 0, "CAN_COLLIDE"]} else {_edit};
        ["BUZZ_Radiation_zeusZoneCreated", [_obj, _tier, round _radius]] call CBA_fnc_serverEvent;
    },
    {},
    [_posASL, _edit]
] call zen_dialog_fnc_create;
