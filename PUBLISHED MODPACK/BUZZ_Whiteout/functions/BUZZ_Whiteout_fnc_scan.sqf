// Check body temperature
params ["_medic", "_patient", "_def"];
private _dose = _patient getVariable ["BUZZ_Whiteout_dose", 0];
([_dose] call BUZZ_Whiteout_fnc_category) params ["_name", "", "_hex"];
private _text = format ["<t size='1.1'>Body temperature: %1</t><br/><t color='%2' size='1.4'>%3</t>", name _patient, _hex, toUpper _name];
if ([_medic] call BUZZ_Whiteout_fnc_canSeeTemp) then {
    _text = _text + format ["<br/>%1 (%2%3 cold)", [_dose] call BUZZ_Whiteout_fnc_tempString, round _dose, "%"];
};
if (_dose >= (missionNamespace getVariable ["BUZZ_Whiteout_sickThreshold", 75])) then {
    _text = _text + "<br/><t color='#ff6633'>HYPOTHERMIC: needs a Thermogenic Stimulant or a fire</t>";
};
if (CBA_missionTime < (_patient getVariable ["BUZZ_Whiteout_wetUntil", -1])) then {_text = _text + "<br/><t color='#59b4ff'>Clothes wet</t>"};
{
    private _left = (_patient getVariable [_x get "var", -1]) - CBA_missionTime;
    private _label = _x getOrDefault ["scanLabel", ""];
    if (_label != "" && {_left > 0}) then {
        _text = _text + format ["<br/><t color='#59b4ff'>%1: %2</t>", _label, [_left, "MM:SS"] call BIS_fnc_secondsToString];
    };
} forEach ((_def get "treatments") select {(_x getOrDefault ["type", ""]) == "timed"});
hintSilent parseText _text;
