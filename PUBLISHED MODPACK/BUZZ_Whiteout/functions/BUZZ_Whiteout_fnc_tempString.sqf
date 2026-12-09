// Temperature text
params ["_dose"];
private _c = 37 - (_dose / 100) * (37 - (missionNamespace getVariable ["BUZZ_Whiteout_tempAtFull", 28]));
if ((missionNamespace getVariable ["BUZZ_Whiteout_tempUnit", 0]) == 1) then {
    format ["%1°F", (_c * 9 / 5 + 32) toFixed 1]
} else {
    format ["%1°C", _c toFixed 1]
}
