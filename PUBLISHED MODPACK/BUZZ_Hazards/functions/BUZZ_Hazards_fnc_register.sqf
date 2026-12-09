// Register hazard
params [["_def", createHashMap, [createHashMap]]];
private _id = toLower (_def getOrDefault ["id", ""]);
if (_id == "") exitWith {diag_log "[BUZZ_Hazards] register: definition has no id"; ""};
_def set ["id", _id];
if !("prefix" in _def) then {_def set ["prefix", "BUZZ_Hazard_" + _id]};
private _prefix = _def get "prefix";

// Defaults
{
    _x params ["_key", "_value"];
    if !(_key in _def) then {_def set [_key, _value]};
} forEach [
    ["name", _id],
    ["enabled", true],
    ["affectAI", false],
    ["meter", true],
    ["lethal", true],
    ["causeOfDeath", (_def getOrDefault ["name", _id]) + " poisoning"],
    ["tiers", []],
    ["defaultTier", 0],
    ["gearSlots", []],
    ["treatments", []],
    ["effects", []],
    ["sickThreshold", 101],
    ["progressOutside", 0],
    ["recoveryMinutes", 20],
    ["deconMinutes", 2],
    ["vehicleProtection", 0],
    ["vehiclePausesSickness", false],
    ["tentRate", 0],
    ["tentClasses", []],
    ["detectionItems", []],
    ["vehicleDetector", true],
    ["fullHealClears", true],
    ["pakMaxDose", 100],
    ["doseLevels", [
        [1,   "CLEAN",    "#59ffd9", [0.35, 1, 0.85, 1]],
        [25,  "LOW",      "#9dff59", [0.62, 1, 0.35, 1]],
        [50,  "MODERATE", "#ffe359", [1, 0.89, 0.35, 1]],
        [75,  "SEVERE",   "#ff9a3c", [1, 0.6, 0.24, 1]],
        [1e9, "CRITICAL", "#ff3c3c", [1, 0.24, 0.24, 1]]
    ]],
    ["monitor", createHashMap],
    ["menu", createHashMap],
    ["scanTitle", (_def getOrDefault ["name", _id]) + " scan"],
    ["scanAction", ""]
];

// Tier keys
{
    if !("key" in _x) then {_x set ["key", toUpper (_x getOrDefault ["name", str _forEachIndex])]};
    _x set ["key", toUpper (_x get "key")];
    if !("name" in _x) then {_x set ["name", _x get "key"]};
} forEach (_def get "tiers");

// Treatment and effect keys
{
    if !("key" in _x) then {_x set ["key", (_x getOrDefault ["type", "treatment"]) + str _forEachIndex]};
    if !("var" in _x) then {_x set ["var", format ["%1_%2%3", _prefix, _x get "key", ["", "Until"] select ((_x getOrDefault ["type", ""]) == "timed")]]};
} forEach (_def get "treatments");
{
    if !("key" in _x) then {_x set ["key", (_x getOrDefault ["type", "effect"]) + str _forEachIndex]};
} forEach (_def get "effects");

// ACE action lookups
private _actions = missionNamespace getVariable ["BUZZ_Hazards_aceActions", createHashMap];
{
    private _cls = _x getOrDefault ["aceAction", ""];
    if (_cls != "") then {_actions set [toLower _cls, [_id, _x get "key"]]};
} forEach (_def get "treatments");
if ((_def get "scanAction") != "") then {_actions set [toLower (_def get "scanAction"), [_id, "#scan"]]};
BUZZ_Hazards_aceActions = _actions;

if (isNil {missionNamespace getVariable (_prefix + "_zones")}) then {missionNamespace setVariable [_prefix + "_zones", []]};
missionNamespace setVariable [_prefix + "_activeZones", []];

BUZZ_Hazards_registry set [_id, _def];
BUZZ_Hazards_order pushBackUnique _id;
_id
