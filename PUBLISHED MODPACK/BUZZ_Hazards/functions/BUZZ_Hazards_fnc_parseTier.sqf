// Parse tier
params ["_def", ["_tier", 0, [0, ""]]];
private _max = (count (_def getOrDefault ["tiers", []])) - 1;
if (_tier isEqualType "") then {
    private _key = toUpper _tier;
    _tier = switch (_key) do {
        case "SAFE": {-2};
        case "DECON";
        case "DECONTAMINATION": {-1};
        default {
            private _idx = (_def get "tiers") findIf {(_x get "key") == _key || {toUpper (_x get "name") == _key}};
            if (_idx > -1) then {_idx} else {parseNumber _key};
        };
    };
};
(round _tier) max -2 min _max
