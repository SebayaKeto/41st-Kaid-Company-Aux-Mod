// Reset unit
params [["_unit", objNull, [objNull]], ["_hazard", "", ["", createHashMap]]];
if (isNull _unit || {!local _unit}) exitWith {};
private _ids = if (_hazard isEqualTo "") then {BUZZ_Hazards_order} else {[([_hazard] call BUZZ_Hazards_fnc_def) getOrDefault ["id", ""]]};
private _vars = allVariables _unit;
{
    private _def = [_x] call BUZZ_Hazards_fnc_def;
    if (count _def > 0) then {
        private _tag = toLower ((_def get "prefix") + "_");
        {
            if (_tag in toLower _x) then {_unit setVariable [_x, nil, true]};
        } forEach _vars;
        [_unit, _def, 0] call BUZZ_Hazards_fnc_setDose;
    };
} forEach _ids;
