// Menu text
params ["_target", "_def", "_dose", "_level"];
([_dose] call BUZZ_Whiteout_fnc_category) params ["_name", "_rgba"];
private _text = format ["Body Temp: %1", _name];
if ([ACE_player] call BUZZ_Whiteout_fnc_canSeeTemp) then {_text = _text + format [" (%1)", [_dose] call BUZZ_Whiteout_fnc_tempString]};
[_text, _rgba]
