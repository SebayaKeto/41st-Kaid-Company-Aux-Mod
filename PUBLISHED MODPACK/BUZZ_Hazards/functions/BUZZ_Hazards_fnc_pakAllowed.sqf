// PAK allowed
params ["_patient"];
(missionNamespace getVariable ["BUZZ_Hazards_order", []]) findIf {
    private _def = BUZZ_Hazards_registry get _x;
    ([_def, "meter", true] call BUZZ_Hazards_fnc_val) && {private _max = [_def, "pakMaxDose", 100] call BUZZ_Hazards_fnc_val; _max < 100 && {(_patient getVariable [(_def get "prefix") + "_dose", 0]) >= _max}}
} < 0
