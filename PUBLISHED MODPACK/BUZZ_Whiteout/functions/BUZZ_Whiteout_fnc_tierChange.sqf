// Tier change
params ["_unit", "_def", "_old", "_new"];
private _breath = _new >= 1 || {(_unit getVariable ["BUZZ_Whiteout_dose", 0]) >= (missionNamespace getVariable ["BUZZ_Whiteout_breathFrom", 10])};
if ((_unit getVariable ["BUZZ_Whiteout_inCold", false]) isNotEqualTo _breath) then {_unit setVariable ["BUZZ_Whiteout_inCold", _breath, true]};
