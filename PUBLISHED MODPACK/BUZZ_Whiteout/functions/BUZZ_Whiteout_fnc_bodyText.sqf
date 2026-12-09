// Body text
params ["_unit", "_dose"];
private _cat = toUpper (([_dose] call BUZZ_Whiteout_fnc_category) select 0);
if ([_unit] call BUZZ_Whiteout_fnc_canSeeTemp) then {format ["%1  %2", _cat, [_dose] call BUZZ_Whiteout_fnc_tempString]} else {_cat}
