// Get value
params ["_def", "_key", ["_default", 0]];
private _value = _def getOrDefault [_key, _default];
switch (typeName _value) do {
    case "STRING": {missionNamespace getVariable [_value, _default]};
    case "CODE": {call _value};
    default {_value};
};
