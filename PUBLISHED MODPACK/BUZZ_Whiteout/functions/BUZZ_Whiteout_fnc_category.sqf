// Temperature category
params ["_dose"];
private _V = {missionNamespace getVariable _this};
switch (true) do {
    case (_dose > (["BUZZ_Whiteout_menuSevere", 75] call _V)):   {["Frozen", [1, 0.4, 0.2, 1], "#ff6633"]};
    case (_dose > (["BUZZ_Whiteout_menuModerate", 50] call _V)): {["Cold", [0.35, 0.66, 1, 1], "#59a8ff"]};
    case (_dose > (["BUZZ_Whiteout_menuMinor", 25] call _V)):    {["Chilly", [0.62, 0.89, 1, 1], "#9fe3ff"]};
    default {["Normal", [1, 1, 1, 1], "#ffffff"]};
}
