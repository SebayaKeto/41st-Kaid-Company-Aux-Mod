params ["_vehicle"];
if (isNull _vehicle) exitWith { false };

private _config = configFile >> "CfgBUZZReinsert";
(getArray (_config >> "laatiClasses")) findIf { _vehicle isKindOf _x } > -1
&& { (getArray (_config >> "notLaatiClasses")) findIf { _vehicle isKindOf _x } == -1 }
