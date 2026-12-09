// Resolve value
params ["_value", ["_default", 0]];
switch (typeName _value) do {
    case "STRING": {missionNamespace getVariable [_value, _default]};
    case "CODE": {call _value};
    default {_value};
};
