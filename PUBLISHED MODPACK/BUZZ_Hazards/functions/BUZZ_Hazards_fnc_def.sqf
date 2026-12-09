// Get hazard definition
params [["_hazard", "", ["", createHashMap]]];
if (_hazard isEqualType createHashMap) exitWith {_hazard};
(missionNamespace getVariable ["BUZZ_Hazards_registry", createHashMap]) getOrDefault [toLower _hazard, createHashMap]
