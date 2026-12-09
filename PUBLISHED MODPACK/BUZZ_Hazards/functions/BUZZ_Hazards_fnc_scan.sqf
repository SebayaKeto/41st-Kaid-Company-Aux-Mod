// Scan
params ["_medic", "_patient", "_hazard"];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if (count _def == 0) exitWith {};
if ("scanCode" in _def) exitWith {[_medic, _patient, _def] call (_def get "scanCode")};
private _dose = _patient getVariable [(_def get "prefix") + "_dose", 0];
([_def, _dose] call BUZZ_Hazards_fnc_describeDose) params ["_sev", "_col"];

private _text = format [
    "<t size='1.1'>%1: %2</t><br/><t color='%3' size='1.3'>%4</t><br/>%5: %6%7",
    _def get "scanTitle", name _patient, _col, _sev, _def getOrDefault ["scanDoseLabel", "Absorbed dose"], round _dose, "%"
];
{
    private _left = (_patient getVariable [_x get "var", -1]) - CBA_missionTime;
    private _label = _x getOrDefault ["scanLabel", ""];
    if (_label != "" && {_left > 0}) then {
        _text = _text + format ["<br/><t color='#59b4ff'>%1: %2</t>", _label, [_left, "MM:SS"] call BIS_fnc_secondsToString];
    };
} forEach ((_def get "treatments") select {(_x getOrDefault ["type", ""]) == "timed"});
hintSilent parseText _text;
