// Standard hazard
params [["_o", createHashMap, [createHashMap]]];

private _id = toLower (_o getOrDefault ["id", "hazard"]);
private _P = _o getOrDefault ["prefix", "BUZZ_Hazard_" + _id];
private _name = _o getOrDefault ["name", _id];
private _lname = toLower _name;
private _cat = _o getOrDefault ["category", _P];
private _meter = _o getOrDefault ["meterName", "dose"];
private _sick = _o getOrDefault ["sicknessWord", "poisoning"];
private _defaults = _o getOrDefault ["defaults", createHashMap];
private _d = {params ["_k", "_v"]; _defaults getOrDefault [_k, _v]};
private _tiers = _o getOrDefault ["tiers", []];
private _treatments = _o getOrDefault ["treatments", []];
private _sounds = _o getOrDefault ["sounds", []];
private _slots = _o getOrDefault ["gearSlots", []];
private _tok = {(_this splitString " -_") joinString ""};
private _L = _o getOrDefault ["labels", createHashMap];
private _set = {
    params ["_suffix", "_type", "_title", "_tip", "_section", "_value", ["_global", 1], ["_script", {}]];
    // Label overrides
    private _ov = _L getOrDefault [_suffix, []];
    if (_ov isNotEqualTo []) then {_title = _ov select 0; _tip = _ov select 1};
    [_P + "_" + _suffix, _type, [_title, _tip], [_cat, _section], _value, _global, _script] call CBA_fnc_addSetting;
};
private _listSetter = {compile format ["%1 = [_this] call BUZZ_Hazards_fnc_parseList", _this]};
private _sec = 0;
private _section = {_sec = _sec + 1; format ["%1. %2", _sec, _this]};

// 1. General
private _s = "General" call _section;
["enabled", "CHECKBOX", format ["Enable %1", _lname], format ["Master switch for all %1 zones.", _lname], _s, ["enabled", true] call _d] call _set;
["affectAI", "CHECKBOX", "Affect AI", format ["When off, only players are affected. NPCs ignore %1.", _lname], _s, ["affectAI", false] call _d] call _set;

// 2. ACE Symptoms
_s = "ACE Symptoms (only used when enabled)" call _section;
["symptoms", "CHECKBOX", "ACE symptoms", format ["Master switch for everything in this section. Off = %1 causes no pain or injuries%2.", _lname, [", only death at 100%", ""] select !(_o getOrDefault ["lethal", true])], _s, ["symptoms", true] call _d] call _set;
["painDose", "SLIDER", format ["Pain from %1 (%2)", _meter, "%"], format ["Requires ACE symptoms. Pain starts at this %1 and rises towards severe pain as the %1 climbs. 100 = never.", _meter], _s, [0, 100, ["painDose", 25] call _d, 0]] call _set;
["fractureDose", "SLIDER", format ["Fractures from %1 (%2)", _meter, "%"], format ["Requires ACE symptoms. A random arm or leg fractures at this %1; more limbs may follow (see the next setting). 100 = never.", _meter], _s, [0, 100, ["fractureDose", 50] call _d, 0]] call _set;
["fractureInterval", "SLIDER", "Fractures: average seconds between", "Requires ACE symptoms. After the first fracture, roughly how often another limb fractures while above the threshold.", _s, [10, 1800, ["fractureInterval", 180] call _d, 0]] call _set;
["bleedDose", "SLIDER", format ["Bleeding wounds from %1 (%2)", _meter, "%"], format ["Requires ACE symptoms. Above this %1 bleeding wounds open, one straight away and then repeatedly (see the next setting). 100 = never.", _meter], _s, [0, 100, ["bleedDose", 75] call _d, 0]] call _set;
["bleedInterval", "SLIDER", "Bleeding: average seconds between wounds", "Requires ACE symptoms. After the first wound, roughly how often a new bleeding wound opens while above the threshold.", _s, [10, 1800, ["bleedInterval", 60] call _d, 0]] call _set;
["blackoutDose", "SLIDER", format ["Blackouts from %1 (%2)", _meter, "%"], format ["Requires ACE symptoms. Above this %1 the unit passes out for 8-20 seconds now and then (see the next setting). 100 = never.", _meter], _s, [0, 100, ["blackoutDose", 75] call _d, 0]] call _set;
["blackoutInterval", "SLIDER", "Blackouts: average seconds between", "Requires ACE symptoms. Roughly how often the unit passes out while above the threshold.", _s, [10, 1800, ["blackoutInterval", 90] call _d, 0]] call _set;

// 3. Lethality
_s = "Lethality" call _section;
{
    private _t = _x;
    private _tn = _t getOrDefault ["name", str _forEachIndex];
    (_t getOrDefault ["minutes", [15, 1, 120, 0]]) params ["_dv", "_min", "_max", ["_dec", 0]];
    [
        "ttd" + (_tn call _tok), "SLIDER",
        _t getOrDefault ["minutesTitle", format ["%1: minutes to %2", _tn, ["full", "death"] select (_o getOrDefault ["lethal", true])]],
        _t getOrDefault ["minutesTooltip", format ["Time an unprotected player takes to reach 100%1 %2 in a %3 zone.", "%", _meter, _tn]],
        _s, [_min, _max, _dv, _dec]
    ] call _set;
} forEach _tiers;
["sickThreshold", "SLIDER", format ["%1 threshold (%2 %3)", (toUpper (_sick select [0, 1])) + (_sick select [1]), "%", _meter], format ["Above this %1, %2 keeps getting worse after leaving a zone until treated. Below it, the body recovers by itself.", _meter, _sick], _s, [0, 100, ["sickThreshold", 10] call _d, 0]] call _set;
["progressOutside", "SLIDER", "Untreated progression after leaving", format ["How fast untreated %1 keeps worsening after you leave, compared with the zone that caused it.", _sick], _s, [0, 1, ["progressOutside", 0.5] call _d, 0, true]] call _set;
["recoveryMinutes", "SLIDER", "Natural recovery (minutes)", format ["Minutes for the body to clear a %1 below the %2 threshold.", _meter, _sick], _s, [1, 240, ["recoveryMinutes", 20] call _d, 0]] call _set;

// 4. Protection
_s = "Protection" call _section;
{
    ["gear" + (_x get "setting"), "EDITBOX", _x get "title", _x getOrDefault ["tooltip", "Classnames, separated by commas."], _s, _x getOrDefault ["default", ""], 1, (_P + "_" + (_x get "listVar")) call _listSetter] call _set;
} forEach _slots;
private _immune = _tiers isNotEqualTo [] && {(_tiers select 0) getOrDefault ["gearImmune", false]};
if (_immune) then {
    ["partialGear", "SLIDER", format ["%1 with only part of the gear", (_tiers select 0) get "name"], format ["Exposure rate in %1 when wearing only some of the protective pieces. 50%2 means they survive twice as long. The full set gives full immunity.", (_tiers select 0) get "name", "%"], _s, [0, 1, ["partialGear", 0.5] call _d, 0, true]] call _set;
};
{
    if !(_forEachIndex == 0 && _immune) then {
        private _tn = _x getOrDefault ["name", str _forEachIndex];
        ["gearProtect" + (_tn call _tok), "SLIDER", format ["Full gear protection in %1", _tn], format ["Exposure reduction in %1 zones for the full protective set.", _tn], _s, [0, 1, _x getOrDefault ["gearProtect", 0], 0, true]] call _set;
        if (_o getOrDefault ["partialPerTier", false]) then {
            ["gearPartial" + (_tn call _tok), "SLIDER", format ["Partial gear protection in %1", _tn], format ["Exposure reduction in %1 zones when wearing only part of the protective set.", _tn], _s, [0, 1, _x getOrDefault ["gearPartial", 0], 0, true]] call _set;
        };
    };
} forEach _tiers;
["vehicleProtection", "SLIDER", "Vehicle protection", format ["Exposure reduction for anyone in any vehicle seat or riding on top of one. 100%1 = nothing is gained. %2 you already have still progresses unless the option below is on.", "%", (toUpper (_sick select [0, 1])) + (_sick select [1])], _s, [0, 1, ["vehicleProtection", 1] call _d, 0, true]] call _set;
["vehiclePausesSickness", "CHECKBOX", "Vehicles pause existing sickness", "When on, being in or on a vehicle also stops sickness you already have from getting worse.", _s, ["vehiclePausesSickness", false] call _d] call _set;

// 5. Treatment
_s = "Treatment" call _section;
private _flushKeys = [];
{
    private _t = _x;
    private _k = _t get "key";
    private _tn = _t getOrDefault ["name", _k];
    private _td = _t getOrDefault ["defaults", createHashMap];
    switch (_t getOrDefault ["type", ""]) do {
        case "timed": {
            [_k + "Duration", "SLIDER", format ["%1: effect duration (minutes)", _tn], format ["How long one %1 works.", toLower _tn], _s, [0.5, 60, _td getOrDefault ["duration", 5], 1]] call _set;
            [_k + "ClearMinutes", "SLIDER", format ["%1: minutes to clear a full %2", _tn, _meter], format ["While %1 works and you are out of the zone, %2 falls at this rate (100%3 in this many minutes).", toLower _tn, _meter, "%"], _s, [1, 120, _td getOrDefault ["clearMinutes", 10], 0]] call _set;
            [_k + "ZoneReduction", "SLIDER", format ["%1: exposure reduction inside zones", _tn], format ["While %1 works, exposure inside a zone is reduced by this much.", toLower _tn], _s, [0, 1, _td getOrDefault ["zoneReduction", 0.5], 0, true]] call _set;
        };
        case "flush": {_flushKeys pushBack _forEachIndex};
        case "instant": {
            [_k + "Amount", "SLIDER", format ["%1: %2 cleared (%3)", _tn, _meter, "%"], format ["%1 removed at once when %2 is given.", (toUpper (_meter select [0, 1])) + (_meter select [1]), toLower _tn], _s, [0, 100, _td getOrDefault ["amount", 25], 0]] call _set;
        };
    };
} forEach _treatments;
["deconMinutes", "SLIDER", format ["Decontamination: minutes to clear a full %1", _meter], format ["Rate at which a Decontamination Zone clears %1.", _meter], _s, [0.5, 60, ["deconMinutes", 2] call _d, 1]] call _set;
["tentRate", "SLIDER", format ["Decon tent: %1 %2 cleared per second", "%", _meter], format ["Standing inside a decontamination tent shields you and clears this much %1 every second. 0 = tents do nothing.", _meter], _s, [0, 10, ["tentRate", 1] call _d, 1]] call _set;
["tentClasses", "EDITBOX", "Decon tent classes", "Exact object classnames that act as decontamination tents, separated by commas. Other tent colours and variants are not affected.", _s, ["tentClasses", "Land_DeconTent_01_yellow_F"] call _d, 1, (_P + "_tentList") call _listSetter] call _set;
{
    private _t = _treatments select _x;
    private _k = _t get "key";
    private _tn = _t getOrDefault ["name", _k];
    private _td = _t getOrDefault ["defaults", createHashMap];
    [_k + "Time", "SLIDER", format ["%1: time to apply (s)", _tn], format ["How long it takes to give a %1.", _tn], _s, [1, 60, _td getOrDefault ["time", 5], 0]] call _set;
    [_k + "FastAmount", "SLIDER", format ["%1: rapid clear amount (%2 %3)", _tn, "%", _meter], format ["%1 removed in the rapid phase right after it is given.", (toUpper (_meter select [0, 1])) + (_meter select [1])], _s, [0, 100, _td getOrDefault ["fastAmount", 35], 0]] call _set;
    [_k + "FastSeconds", "SLIDER", format ["%1: rapid clear time (s)", _tn], "The rapid phase removes its amount evenly over this many seconds.", _s, [1, 300, _td getOrDefault ["fastSeconds", 10], 0]] call _set;
    [_k + "SlowAmount", "SLIDER", format ["%1: slow clear amount (%2 %3)", _tn, "%", _meter], format ["Extra %1 removed slowly, running alongside the rapid phase.", _meter], _s, [0, 100, _td getOrDefault ["slowAmount", 20], 0]] call _set;
    [_k + "SlowMinutes", "SLIDER", format ["%1: slow clear time (minutes)", _tn], "The slow phase removes its amount evenly over this many minutes.", _s, [0.5, 60, _td getOrDefault ["slowMinutes", 5], 1]] call _set;
    [_k + "FatalEffect", "SLIDER", format ["%1: effect on Fatal patients", _tn], "A patient at Fatal (see ACE Medical Menu) gets only this much of the normal effect. 50% = half the amount cleared.", _s, [0, 1, _td getOrDefault ["fatalEffect", 0.5], 0, true]] call _set;
    [_k + "Pain", "SLIDER", format ["%1: pain caused", _tn], "Pain added to the patient when it is given (ACE pain, 0-1).", _s, [0, 1, _td getOrDefault ["pain", 0.3], 2]] call _set;
    [_k + "Medic", "LIST", format ["%1: who can give it", _tn], format ["Medical training needed to give a %1.", _tn], _s, [[0, 1, 2], ["Anyone", "Medics", "Doctors"], _td getOrDefault ["medic", 1]]] call _set;
    [_k + "Location", "LIST", format ["%1: where it can be given", _tn], "Restrict it to medical vehicles and/or medical facilities.", _s, [[0, 1, 2, 3], ["Anywhere", "Medical vehicles", "Medical facilities", "Medical vehicles and facilities"], _td getOrDefault ["location", 0]]] call _set;
    [_k + "Self", "LIST", format ["%1: self-treatment", _tn], "Whether someone can give it to themselves.", _s, [[0, 1, 2], ["No", "Yes", "Doctors only"], _td getOrDefault ["self", 1]]] call _set;
} forEach _flushKeys;
["pakMaxDose", "SLIDER", format ["PAK / Bacta Tank: max %1 %2 (%3)", _lname, _meter, "%"], format ["A Personal Aid Kit or Bacta Tank can only be used on a patient whose %1 %2 is below this. 100 = no limit.", _lname, _meter], _s, [0, 100, ["pakMaxDose", 25] call _d, 0]] call _set;

// 6. Detection
_s = "Detection" call _section;
private _device = _o getOrDefault ["deviceName", _name + " Monitor"];
["monitorItems", "EDITBOX", "Detection device items", format ["Items that power the side-panel %1 and the ACE scan action. Leave empty to give everyone a monitor.", _device], _s, ["monitorItems", ""] call _d, 1, (_P + "_monitorList") call _listSetter] call _set;
["monitorClicks", "CHECKBOX", "Detector clicks", format ["While a player has the %1 panel open inside a zone, it makes its detector sound. Everyone nearby hears it.", _device], _s, ["monitorClicks", true] call _d] call _set;
["monitorClickVolume", "SLIDER", "Detector click volume (wearer)", "How loud the clicks are for the player holding the monitor. Nearby players hear a 3D copy.", _s, [0, 5, ["monitorClickVolume", 1] call _d, 1], 0] call _set;
["monitorClickRange", "SLIDER", "Detector click range (m)", "How far away other players can hear the detector clicks.", _s, [1, 50, ["monitorClickRange", 10] call _d, 0]] call _set;

// 7. ACE Medical Menu
_s = "ACE Medical Menu" call _section;
private _sickName = _o getOrDefault ["sicknessName", _name + " Sickness"];
["medicalMenu", "CHECKBOX", format ["Show %1", _sickName], format ["Adds a '%1' line to the ACE medical menu overview. Only players carrying a detection device see it.", _sickName], _s, ["medicalMenu", true] call _d] call _set;
{
    _x params ["_lvl", "_dv"];
    ["menu" + _lvl, "SLIDER", format ["%1 from (%2 %3)", _lvl, "%", _meter], format ["%1 above which the menu shows '%2: %3'.", (toUpper (_meter select [0, 1])) + (_meter select [1]), _sickName, _lvl], _s, [0, 100, ["menu" + _lvl, _dv] call _d, 0]] call _set;
} forEach [["Minor", 3], ["Moderate", 25], ["Severe", 66], ["Fatal", 90]];

// 8. Sounds
{
    private _k = _x get "key";
    private _sn = _x getOrDefault ["name", _k];
    private _sd = _x getOrDefault ["defaults", createHashMap];
    _s = _sn call _section;
    [_k, "CHECKBOX", _sn, _x getOrDefault ["tooltip", format ["Players with %1 make this sound now and then. Everyone nearby hears it.", toLower _sickName]], _s, _sd getOrDefault ["enabled", true]] call _set;
    [_k + "Dose", "SLIDER", format ["%1 from (%2 %3)", _sn, "%", _meter], format ["Starts above this %1.", _meter], _s, [0, 100, _sd getOrDefault ["dose", 10], 0]] call _set;
    [_k + "Interval", "SLIDER", "Average seconds between", format ["How often it happens just above the threshold. It gets up to 4x more frequent as the %1 nears 100%2.", _meter, "%"], _s, [10, 600, _sd getOrDefault ["interval", 60], 0]] call _set;
    [_k + "Volume", "SLIDER", "Volume (own unit)", "How loud it is for the player making it. Nearby players hear a 3D copy.", _s, [0, 5, _sd getOrDefault ["volume", 1], 1], 0] call _set;
    [_k + "Range", "SLIDER", "Range (m)", "How far away other players can hear it.", _s, [1, 100, _sd getOrDefault ["range", 20], 0]] call _set;
} forEach _sounds;

// Definition
private _v = {_P + "_" + _this};
private _def = +_o;
{
    _x params ["_key", "_value"];
    if !(_key in _def) then {_def set [_key, _value]};
} forEach [
    ["id", _id],
    ["prefix", _P],
    ["name", _name],
    ["enabled", "enabled" call _v],
    ["affectAI", "affectAI" call _v],
    ["sickThreshold", "sickThreshold" call _v],
    ["progressOutside", "progressOutside" call _v],
    ["recoveryMinutes", "recoveryMinutes" call _v],
    ["vehicleProtection", "vehicleProtection" call _v],
    ["vehiclePausesSickness", "vehiclePausesSickness" call _v],
    ["deconMinutes", "deconMinutes" call _v],
    ["tentRate", "tentRate" call _v],
    ["tentClasses", "tentList" call _v],
    ["detectionItems", "monitorList" call _v],
    ["detectorClicks", "monitorClicks" call _v],
    ["detectorVolume", "monitorClickVolume" call _v],
    ["detectorRange", "monitorClickRange" call _v],
    ["pakMaxDose", "pakMaxDose" call _v],
    ["deviceName", _device]
];

// Tiers
private _tiersOut = [];
{
    private _t = +_x;
    private _tn = _t getOrDefault ["name", str _forEachIndex];
    if !("minutesToFull" in _t) then {_t set ["minutesToFull", ("ttd" + (_tn call _tok)) call _v]};
    if (_forEachIndex == 0 && _immune) then {
        if !("gearFull" in _t) then {_t set ["gearFull", 1]};
        if !("gearPartial" in _t) then {_t set ["gearPartial", compile format ["1 - %1", "partialGear" call _v]]};
    } else {
        if !("gearFull" in _t) then {_t set ["gearFull", ("gearProtect" + (_tn call _tok)) call _v]};
        if !("gearPartial" in _t) then {_t set ["gearPartial", if (_o getOrDefault ["partialPerTier", false]) then {("gearPartial" + (_tn call _tok)) call _v} else {0}]};
    };
    _t deleteAt "minutes";
    _tiersOut pushBack _t;
} forEach _tiers;
_def set ["tiers", _tiersOut];

// Gear
_def set ["gearSlots", _slots apply {[_x get "slot", (_x get "listVar") call _v]}];

// Treatments
_def set ["treatments", _treatments apply {
    private _t = +_x;
    private _k = _t get "key";
    private _wire = switch (_t getOrDefault ["type", ""]) do {
        case "timed": {[
            ["duration", compile format ["60 * %1", (_k + "Duration") call _v]],
            ["clearMinutes", (_k + "ClearMinutes") call _v],
            ["zoneReduction", (_k + "ZoneReduction") call _v]
        ]};
        case "flush": {[
            ["fastAmount", (_k + "FastAmount") call _v],
            ["fastSeconds", (_k + "FastSeconds") call _v],
            ["slowAmount", (_k + "SlowAmount") call _v],
            ["slowSeconds", compile format ["60 * %1", (_k + "SlowMinutes") call _v]],
            ["fatalEffect", (_k + "FatalEffect") call _v],
            ["fatalDose", "menuFatal" call _v],
            ["pain", (_k + "Pain") call _v]
        ]};
        case "instant": {[["amount", (_k + "Amount") call _v]]};
        default {[]};
    };
    {
        _x params ["_key", "_value"];
        if !(_key in _t) then {_t set [_key, _value]};
    } forEach _wire;
    _t deleteAt "defaults";
    _t
}];

// Effects
private _effects = [
    createHashMapFromArray [["key", "pain"], ["type", "pain"], ["master", "symptoms" call _v], ["dose", "painDose" call _v]],
    createHashMapFromArray [["key", "fracture"], ["type", "fracture"], ["master", "symptoms" call _v], ["dose", "fractureDose" call _v], ["interval", "fractureInterval" call _v]],
    createHashMapFromArray [["key", "bleed"], ["type", "bleed"], ["master", "symptoms" call _v], ["dose", "bleedDose" call _v], ["interval", "bleedInterval" call _v]],
    createHashMapFromArray [["key", "blackout"], ["type", "blackout"], ["master", "symptoms" call _v], ["dose", "blackoutDose" call _v], ["interval", "blackoutInterval" call _v]]
];
{
    private _k = _x get "key";
    _effects pushBack createHashMapFromArray [
        ["key", _k], ["type", "sound"], ["master", _k call _v], ["dose", (_k + "Dose") call _v],
        ["interval", (_k + "Interval") call _v], ["volume", (_k + "Volume") call _v], ["range", (_k + "Range") call _v],
        ["classes", _x getOrDefault ["classes", []]]
    ];
} forEach _sounds;
_def set ["effects", _effects + (_o getOrDefault ["effects", []])];

// Medical menu
private _menu = +(_o getOrDefault ["menu", createHashMap]);
{
    _x params ["_key", "_value"];
    if !(_key in _menu) then {_menu set [_key, _value]};
} forEach [
    ["enabled", "medicalMenu" call _v],
    ["label", _sickName],
    ["levels", [
        ["menuFatal" call _v, "Fatal", [1, 0, 0, 1]],
        ["menuSevere" call _v, "Severe", [1, 0.33, 0, 1]],
        ["menuModerate" call _v, "Moderate", [1, 0.67, 0, 1]],
        ["menuMinor" call _v, "Minor", [1, 1, 0, 1]]
    ]]
];
_def set ["menu", _menu];

{_def deleteAt _x} forEach ["defaults", "sounds", "category", "meterName", "sicknessWord", "partialPerTier", "labels"];
_def
