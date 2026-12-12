// BUZZ_Whiteout pre-init

private _H = {createHashMapFromArray _this};
private _add = {
    params ["_name", "_type", "_title", "_tip", "_cat", "_section", "_value", ["_global", 1], ["_script", {}]];
    [_name, _type, [_title, _tip], [_cat, _section], _value, _global, _script] call CBA_fnc_addSetting;
};
private _listSetter = {compile format ["%1 = [_this] call BUZZ_Hazards_fnc_parseList", _this]};

// COLD
private _opts = [
    ["id", "cold"],
    ["prefix", "BUZZ_Whiteout"],
    ["name", "Cold"],
    ["category", "BUZZ_Whiteout"],
    ["meterName", "cold"],
    ["sicknessWord", "hypothermia"],
    ["sicknessName", "Body Temp"],
    ["causeOfDeath", "Hypothermia"],
    ["deviceName", "Thermal Sensor"],
    ["lethal", false],
    ["naturalRecovery", false],
    ["defaultTier", 1],
    ["scanAction", "BUZZ_Whiteout_CheckTemp"],
    ["scanCode", {_this call BUZZ_Whiteout_fnc_scan}],
    ["partialPerTier", true],

    ["tiers", [
        [
            ["key", "CHILLY"], ["name", "Chilly"], ["minutes", [45, 1, 240, 0]], ["gearImmune", true],
            ["minutesTitle", "Chilly: minutes to pass out"],
            ["minutesTooltip", "Time an unprotected player takes to go from normal (37 C) to passed out (100% cold) in a Chilly zone. The right armour and helmet make you immune here."],
            ["fieldLabel", "CHILLY  -4°C"], ["fieldColor", "text"], ["reading", 0],
            ["radarColor", [0.6, 0.85, 1, 1]], ["detectorSound", "BUZZ_Whiteout_sensor_0"],
            ["zeusLabel", "Chilly (immune with cold-weather armour)"],
            ["rateCode", {_this call BUZZ_Whiteout_fnc_rate}]
        ] call _H,
        [
            ["key", "FREEZING"], ["name", "Freezing"], ["minutes", [20, 1, 120, 0]], ["gearProtect", 0.5], ["gearPartial", 0.25],
            ["minutesTitle", "Freezing: minutes to pass out"],
            ["minutesTooltip", "Time an unprotected player takes to reach 100% cold in a Freezing zone."],
            ["fieldLabel", "FREEZING  -18°C"], ["fieldColor", "warn"], ["reading", 0],
            ["radarColor", [0.3, 0.55, 1, 1]], ["detectorSound", "BUZZ_Whiteout_sensor_1"],
            ["zeusLabel", "Freezing (breath, light snow)"],
            ["rateCode", {_this call BUZZ_Whiteout_fnc_rate}]
        ] call _H,
        [
            ["key", "WHITEOUT"], ["name", "Whiteout"], ["minutes", [8, 0.5, 60, 1]], ["gearProtect", 0.3], ["gearPartial", 0.15],
            ["minutesTitle", "Whiteout: minutes to pass out"],
            ["minutesTooltip", "Time an unprotected player takes to reach 100% cold in a Whiteout zone."],
            ["fieldLabel", "WHITEOUT  -40°C"], ["fieldColor", "error"], ["reading", 0],
            ["radarColor", [0.95, 0.95, 1, 1]], ["detectorSound", "BUZZ_Whiteout_sensor_2"],
            ["zeusLabel", "Whiteout (heavy snow)"],
            ["rateCode", {_this call BUZZ_Whiteout_fnc_rate}]
        ] call _H
    ]],

    ["gearSlots", [
        [["slot", "vest"], ["setting", "Armour"], ["listVar", "armourList"], ["title", "Cold-weather armour"],
         ["tooltip", "Armour (vest) classnames, separated by commas. Leave empty to only check the uniform and helmet lists."],
         ["default", ""]] call _H,
        [["slot", "uniform"], ["setting", "Uniforms"], ["listVar", "uniformList"], ["title", "Cold-weather uniforms"],
         ["tooltip", "Insulated uniform classnames, separated by commas. Leave empty to skip the uniform check."],
         ["default", "FST_Uniform_Snowfox, FST_Uniform_Arctic"]] call _H,
        [["slot", "headgear"], ["setting", "Helmets"], ["listVar", "helmetList"], ["title", "Cold-weather helmets"],
         ["tooltip", "Insulated or sealed helmet classnames, separated by commas."],
         ["default", "FST_Airborne_Helmet_Arctic, FST_P2_Helmet_Polar, FST_P2_Helmet_Snowfox, FST_Environmental_Helmet, FST_Environmental_Helmet_NCO, FST_Environmental_Helmet_Woodland"]] call _H
    ]],

    ["treatments", [
        [
            ["type", "timed"], ["key", "battery"], ["name", "Armour Battery"], ["var", "BUZZ_Whiteout_batteryUntil"],
            ["aceAction", "BUZZ_Whiteout_Battery"], ["menuLabel", "Armour Heating"], ["scanLabel", "Armour heating"],
            ["clearBelow", -1],
            ["defaults", [["duration", 10], ["clearMinutes", 30], ["zoneReduction", 0.5]] call _H]
        ] call _H,
        [
            ["type", "timed"], ["key", "cocoa"], ["name", "Hot Cocoa"], ["var", "BUZZ_Whiteout_cocoaUntil"],
            ["aceAction", "BUZZ_Whiteout_Cocoa"], ["menuLabel", "Hot Cocoa"], ["scanLabel", "Hot cocoa"],
            ["clearBelow", -1],
            ["defaults", [["duration", 5], ["clearMinutes", 20], ["zoneReduction", 0.25]] call _H]
        ] call _H,
        [
            ["type", "timed"], ["key", "stimResist"], ["name", "Stimulant Cold Resistance"], ["var", "BUZZ_Whiteout_stimResistUntil"],
            ["menuLabel", "Cold Resistance"], ["scanLabel", "Cold resistance (stimulant)"],
            ["clearBelow", -1],
            ["defaults", [["duration", 10], ["clearMinutes", 30], ["zoneReduction", 0.5]] call _H]
        ] call _H,
        [
            ["type", "flush"], ["key", "stim"], ["name", "Thermogenic Stimulant"], ["var", "BUZZ_Whiteout_stim"],
            ["aceAction", "BUZZ_Whiteout_ThermogenicStim"], ["menuLabel", "Thermogenic Stimulant"], ["replacesNoIv", false],
            // Cold resistance
            ["onTreat", {
                params ["_unit"];
                _unit setVariable ["BUZZ_Whiteout_stimResistUntil", CBA_missionTime + 60 * (missionNamespace getVariable ["BUZZ_Whiteout_stimResistDuration", 10]), true];
            }],
            ["defaults", [["time", 5], ["fastAmount", 35], ["fastSeconds", 5], ["slowAmount", 0], ["slowMinutes", 0.5], ["fatalEffect", 1], ["pain", 0], ["medic", 1], ["location", 0], ["self", 1]] call _H]
        ] call _H
    ]],

    ["sounds", [
        [
            ["key", "cough"], ["name", "Coughing"],
            ["tooltip", "Cold players cough now and then. Everyone nearby hears it."],
            ["classes", ["BUZZ_Whiteout_cough_0", "BUZZ_Whiteout_cough_1", "BUZZ_Whiteout_cough_2"]],
            ["defaults", [["enabled", true], ["dose", 20], ["interval", 60], ["volume", 1], ["range", 15]] call _H]
        ] call _H
    ]],

    ["defaults", [
        ["painDose", 100], ["fractureDose", 100], ["bleedDose", 100], ["blackoutDose", 100],
        ["sickThreshold", 75],
        ["progressOutside", 0.1],
        ["partialGear", 0.5],
        ["vehicleProtection", 1],
        ["vehiclePausesSickness", true],
        ["deconMinutes", 10],
        ["tentRate", 0.1],
        ["tentClasses", ""],
        ["pakMaxDose", 25],
        ["monitorItems", "BUZZ_Whiteout_ThermalSensor"],
        ["monitorClicks", false],
        ["monitorClickVolume", 0.6],
        ["monitorClickRange", 5],
        ["menuMinor", 25], ["menuModerate", 50], ["menuSevere", 75], ["menuFatal", 95]
    ] call _H],

    ["doseLevels", [
        [25,  "NORMAL", "#ffffff", [1, 1, 1, 1]],
        [50,  "CHILLY", "#9fe3ff", [0.62, 0.89, 1, 1]],
        [75,  "COLD",   "#59a8ff", [0.35, 0.66, 1, 1]],
        [1e9, "FROZEN", "#ff6633", [1, 0.4, 0.2, 1]]
    ]],

    ["menu", [
        ["requiresDevice", false],
        ["noneName", "Normal"],
        ["levels", [
            ["BUZZ_Whiteout_menuSevere", "Frozen", [1, 0.4, 0.2, 1]],
            ["BUZZ_Whiteout_menuModerate", "Cold", [0.35, 0.66, 1, 1]],
            ["BUZZ_Whiteout_menuMinor", "Chilly", [0.62, 0.89, 1, 1]]
        ]],
        ["textCode", {_this call BUZZ_Whiteout_fnc_menuText}]
    ] call _H],

    ["monitor", [
        ["title", "THERMAL"], ["fieldLabel", "AIR"], ["doseLabel", "BODY"], ["gearLabel", "KIT"],
        ["treatmentLabel", "BATTERY"], ["treatmentKey", "battery"], ["unit", ""],
        ["gearStates", ["EXPOSED", "PARTIAL", "INSULATED"]],
        ["none", ["MILD", "text", 0]],
        ["safe", ["SHELTERED", "text", 0]],
        ["decon", ["HEATED", "good", 0]],
        ["doseWarn", 50], ["doseError", 75],
        ["panelMatch", "buzz_whiteout"],
        ["noDevice", "NO SENSOR"], ["ownStatusAlways", true],
        ["doseText", {params ["_unit", "_def", "_dose"]; [_unit, _dose] call BUZZ_Whiteout_fnc_bodyText}],
        // Stepped bar for non-medics
        ["barCode", {
            params ["_unit", "_def", "_dose"];
            if ([_unit] call BUZZ_Whiteout_fnc_canSeeTemp) exitWith {_dose / 100};
            private _name = toUpper (([_dose] call BUZZ_Whiteout_fnc_category) select 0);
            [0, 0.33, 0.66, 1] select ((["NORMAL", "CHILLY", "COLD", "FROZEN"] find _name) max 0)
        }]
    ] call _H],

    ["zeus", [
        ["category", "BUZZ Whiteout"], ["name", "Cold Zone"],
        ["deconLabel", "Heated area (slowly warms)"], ["safeLabel", "Sheltered area (no cold)"],
        ["icon", "\BUZZ_Whiteout\data\BUZZ_Whiteout_sensor_ca.paa"]
    ] call _H],

    ["labels", [
        ["enabled", ["Enable cold", "Master switch for all cold zones. Zeus can also switch it off and on for one mission (BUZZ Hazards > Cold: OFF (kill) / Cold: ON)."]],
        ["affectAI", ["Affect AI", "When off, only players get cold."]],
        ["symptoms", ["ACE symptoms", "Optional extra ACE injuries from cold. All off by default; the cold stages are in 'BUZZ_Whiteout - Cold Effects'."]],
        ["sickThreshold", ["Hypothermic threshold (% cold)", "From this much cold a unit is Hypothermic: vehicles and batteries stop warming them, and the cold slowly keeps getting worse until they get a Thermogenic Stimulant, a campfire or a heated area."]],
        ["progressOutside", ["Hypothermic: worsening after leaving the cold", "How fast a Hypothermic unit keeps getting colder after leaving a zone, compared with the zone that caused it. 0 = they hold steady."]],
        ["recoveryMinutes", ["Natural recovery (not used by cold)", "Cold has its own warming rules (moving, vehicles, campfires). See 'BUZZ_Whiteout - Cold Effects'."]],
        ["partialGear", ["Chilly with only part of the cold-weather kit", "Cold rate in Chilly zones when wearing only part of the kit. The full kit makes you immune in Chilly."]],
        ["vehicleProtection", ["Vehicles: cold protection", "Cold blocked for anyone in a vehicle seat or riding on top. 100% = none."]],
        ["vehiclePausesSickness", ["Vehicles stop Hypothermic worsening", "When on, being in or on a vehicle stops a Hypothermic unit getting colder (they still need a Thermogenic Stimulant or heat to recover)."]],
        ["deconMinutes", ["Heated Area: minutes to warm fully", "How fast a Heated Area module slowly warms people from 100% cold back to normal."]],
        ["tentRate", ["Heated tents: % cold cleared per second", "Standing inside one of the heated tent classes below shelters you and warms you this fast. 0 = tents do nothing."]],
        ["tentClasses", ["Heated tent classes", "Exact object classnames that act as heated shelters, separated by commas. Empty = none."]],
        ["pakMaxDose", ["PAK / Bacta Tank: max cold (%)", "A Personal Aid Kit or Bacta Tank can only be used on a patient below this much cold. 100 = no limit."]],
        ["monitorItems", ["Thermal Sensor items", "Items needed to see cold zones (air reading and zone ring) on the side panel. Vehicles have one built in. Everyone always sees their own body, kit and battery timer. Empty = everyone sees zones."]],
        ["monitorClicks", ["Sensor beeps", "While a player has the Thermal Sensor panel open in the cold, it beeps faster the colder it gets."]],
        ["medicalMenu", ["Show Body Temp", "Adds a 'Body Temp' line to the ACE medical menu (Normal / Chilly / Cold / Frozen). Medics also see the temperature."]],
        ["menuMinor", ["Chilly from (% cold)", "Body temperature category shown to everyone."]],
        ["menuModerate", ["Cold from (% cold)", "Body temperature category shown to everyone."]],
        ["menuSevere", ["Frozen from (% cold)", "Body temperature category shown to everyone."]],
        ["menuFatal", ["Critical from (% cold)", "The Thermogenic Stimulant works at its 'effect on Fatal patients' strength from here."]],
        ["batteryClearMinutes", ["Armour Battery: (not used)", "Battery warming is set in 'BUZZ_Whiteout - Cold Effects' > 3."]],
        ["cocoaClearMinutes", ["Hot Cocoa: (not used)", "Cocoa does not warm you. It only slows the cold (its cold reduction) and cancels cold movement penalties."]],
        ["stimResistClearMinutes", ["Stimulant Cold Resistance: (not used)", "The stimulant only resists cold; the 35% comes from its rapid clear below."]],
        ["stimResistDuration", ["Stimulant Cold Resistance: duration (minutes)", "How long a Thermogenic Stimulant keeps resisting the cold."]],
        ["stimResistZoneReduction", ["Stimulant Cold Resistance: cold reduction", "While it lasts, cold builds this much slower."]]
    ] call _H],

    ["onUnitTick",   {_this call BUZZ_Whiteout_fnc_unitTick}],
    ["onTierChange", {_this call BUZZ_Whiteout_fnc_tierChange}],
    ["onFull",       {_this call BUZZ_Whiteout_fnc_collapse}],
    ["onDisabled",   {{
        if (!isPlayer _x) then {[_x, false] call BUZZ_Whiteout_fnc_applySpeed};
        [_x, "", true] call BUZZ_Whiteout_fnc_thawWeapon;
    } forEach (allUnits select {local _x})}]
] call _H;

private _def = [_opts] call BUZZ_Hazards_fnc_standardHazard;
_def set ["lethal", "BUZZ_Whiteout_lethal"];
{
    if (_forEachIndex > 0) then {_x set ["gearPartial", "BUZZ_Whiteout_gearPartial" + (_x get "name")]};
} forEach (_def get "tiers");
[_def] call BUZZ_Hazards_fnc_register;

["BUZZ_Whiteout_lethal", "CHECKBOX", "Cold can kill", "Off (default): at 100% cold the unit passes out, again and again until warmed below 100%.\nOn: 100% cold kills.", "BUZZ_Whiteout", "1. General", false] call _add;

// Cold effects
private _c = "BUZZ_Whiteout - Cold Effects";
private _s = "1. Body temperature";
["BUZZ_Whiteout_tempUnit", "LIST", "Temperature unit", "How body temperatures are shown to you (your own setting).", _c, _s, [[0, 1], ["Celsius", "Fahrenheit"], 0], 0] call _add;
["BUZZ_Whiteout_tempAtFull", "SLIDER", "Body temperature at 100% cold (C)", "0% cold = 37.0 C (98.6 F). The temperature falls evenly to this value at 100%.", _c, _s, [20, 35, 28, 1]] call _add;
["BUZZ_Whiteout_exactTemp", "LIST", "Who sees exact temperatures", "Everyone else only sees Normal / Chilly / Cold / Frozen.", _c, _s, [[0, 1, 2], ["Everyone", "Medics and doctors", "Doctors only"], 1]] call _add;

_s = "2. Cold stages";
["BUZZ_Whiteout_breathFrom", "SLIDER", "Visible breath from (% cold)", "From here units breathe out visible vapour, and see their own. Freezing and Whiteout zones always show it.", _c, _s, [0, 100, 10, 0]] call _add;
["BUZZ_Whiteout_slowFrom", "SLIDER", "Move slower from (% cold)", "From here units move at the 'slowed speed' below. Hot Cocoa cancels movement penalties while it lasts.", _c, _s, [0, 100, 20, 0]] call _add;
["BUZZ_Whiteout_slowSpeed", "SLIDER", "Slowed speed", "Movement speed from the threshold above.", _c, _s, [0.3, 1, 0.85, 0, true]] call _add;
["BUZZ_Whiteout_reloadFrom", "SLIDER", "Reload slower from (% cold)", "From here reloading takes longer (numb fingers).", _c, _s, [0, 100, 35, 0]] call _add;
["BUZZ_Whiteout_reloadSpeed", "SLIDER", "Reload speed", "Reload animation speed from the threshold above. 65% = about 1.5x as long.", _c, _s, [0.3, 1, 0.65, 0, true]] call _add;
["BUZZ_Whiteout_jamFrom", "SLIDER", "Frozen barrel from (% cold)", "From here a shot can freeze condensate in the barrel. Cleared with ACE Self > Cold > Clear Frozen Condensate.", _c, _s, [0, 100, 50, 0]] call _add;
["BUZZ_Whiteout_jamChance", "SLIDER", "Frozen barrel: chance per shot (%)", "0 = never.", _c, _s, [0, 25, 0.5, 1]] call _add;
["BUZZ_Whiteout_slipFrom", "SLIDER", "Slip more from (% cold)", "From here running or sprinting units can slip and fall anywhere (no fall damage). In Ice zones the ice chance is added on top.", _c, _s, [0, 100, 75, 0]] call _add;
["BUZZ_Whiteout_slipChance", "SLIDER", "Cold slips: chance per second running (%)", "Sprinting doubles it. 0 = never.", _c, _s, [0, 10, 1, 1]] call _add;
["BUZZ_Whiteout_crawlFrom", "SLIDER", "Barely moving from (% cold)", "From here units move at the 'barely moving speed'.", _c, _s, [0, 100, 95, 0]] call _add;
["BUZZ_Whiteout_crawlSpeed", "SLIDER", "Barely moving speed", "Movement speed from the threshold above (25% = a 75% reduction).", _c, _s, [0.1, 1, 0.25, 0, true]] call _add;

_s = "3. Recovery and warmth";
["BUZZ_Whiteout_vehicleRecoverBelow", "SLIDER", "Vehicles warm you below (% cold)", "Sitting in any vehicle warms you back up while you are below this much cold.", _c, _s, [0, 100, 75, 0]] call _add;
["BUZZ_Whiteout_vehicleWarmRate", "SLIDER", "Vehicles: % cold cleared per second", "0 = vehicles only shelter.", _c, _s, [0, 2, 0.25, 2]] call _add;
["BUZZ_Whiteout_moveRecoverBelow", "SLIDER", "Moving warms you below (% cold)", "Walking or running out of the cold warms you back up while you are below this much cold.", _c, _s, [0, 100, 30, 0]] call _add;
["BUZZ_Whiteout_moveWarmRate", "SLIDER", "Moving: % cold cleared per second", "0 = off.", _c, _s, [0, 1, 0.05, 2]] call _add;
["BUZZ_Whiteout_batteryWarm", "SLIDER", "Armour Battery: % cold cleared per second", "Out of the cold, a running battery warms you this fast until you are Hypothermic. In Chilly and Freezing zones it holds your temperature steady instead, and in Whiteout it only slows the cold. 0.1 = 1% every 10 s.", _c, _s, [0, 1, 0.1, 2]] call _add;
["BUZZ_Whiteout_fireRadius", "SLIDER", "Campfires and fires: radius (m)", "Within this distance of anything burning (EOD campfires, fire barrels, wrecks) you are sheltered from the cold and slowly warm up, even when Hypothermic. 0 = off.", _c, _s, [0, 15, 5, 1]] call _add;
["BUZZ_Whiteout_fireWarmRate", "SLIDER", "Campfires and fires: % cold cleared per second", "How fast a fire ticks your temperature back up. 0.1 = 100% cold to normal in about 17 minutes.", _c, _s, [0, 2, 0.1, 2]] call _add;
["BUZZ_Whiteout_heatClasses", "EDITBOX", "Heater classes", "Extra object classnames that always warm like a fire (heaters, generators...), separated by commas.", _c, _s, "", 1, "BUZZ_Whiteout_heatList" call _listSetter] call _add;
["BUZZ_Whiteout_wetMultiplier", "SLIDER", "Wet clothes: cold multiplier", "After wading or swimming (water above the knees) you get cold this many times faster until dry. A fire dries you at once.", _c, _s, [1, 5, 2, 1]] call _add;
["BUZZ_Whiteout_wetMinutes", "SLIDER", "Wet clothes: minutes to dry", "", _c, _s, [0, 30, 5, 1]] call _add;
["BUZZ_Whiteout_rainEffect", "SLIDER", "Rain or sleet: extra cold", "In the open in full rain you get cold this much faster. Ignored under a roof or in a vehicle.", _c, _s, [0, 2, 1, 0, true]] call _add;
["BUZZ_Whiteout_nightMultiplier", "SLIDER", "Night: cold multiplier", "Cold builds this many times faster at night.", _c, _s, [1, 3, 1.25, 2]] call _add;

_s = "4. Campfires and Rub Hands";
["BUZZ_Whiteout_fireWho", "LIST", "Who can build campfires", "ACE self-interaction 'Build Campfire'.", _c, _s, [[0, 1, 2], ["Anyone", "EOD and engineers", "EOD only"], 1]] call _add;
["BUZZ_Whiteout_fireBuildTime", "SLIDER", "Campfire: build time (s)", "", _c, _s, [1, 60, 10, 0]] call _add;
["BUZZ_Whiteout_fireBurnMinutes", "SLIDER", "Campfire: burns for (minutes)", "Built campfires go out and disappear after this long. 0 = until put out or deleted by Zeus.", _c, _s, [0, 120, 30, 0]] call _add;
["BUZZ_Whiteout_fireItem", "EDITBOX", "Campfire: item needed", "Item classname needed to build a campfire. Empty = no item needed.", _c, _s, "BUZZ_Whiteout_FireKit"] call _add;
["BUZZ_Whiteout_fireConsume", "CHECKBOX", "Campfire: item used up", "Building a campfire uses up one of the item above.", _c, _s, true] call _add;
["BUZZ_Whiteout_rubAmount", "SLIDER", "Rub Hands: % cold removed", "ACE self-interaction 'Rub Hands'.", _c, _s, [0, 10, 2, 1]] call _add;
["BUZZ_Whiteout_rubUses", "SLIDER", "Rub Hands: uses before a cooldown", "", _c, _s, [1, 10, 3, 0]] call _add;
["BUZZ_Whiteout_rubCooldown", "SLIDER", "Rub Hands: cooldown (s)", "", _c, _s, [0, 120, 10, 0]] call _add;

_s = "5. Visuals (your own settings)";
["BUZZ_Whiteout_grey", "CHECKBOX", "Greyscale when cold", "Your view loses colour as you get colder.", _c, _s, true, 0] call _add;
["BUZZ_Whiteout_greyFrom", "SLIDER", "Greyscale from (% cold)", "", _c, _s, [0, 100, 25, 0], 0] call _add;
["BUZZ_Whiteout_frost", "CHECKBOX", "Frozen screen edges", "Frost creeps in from the edges of your screen as you get colder.", _c, _s, true, 0] call _add;
["BUZZ_Whiteout_frostFrom", "SLIDER", "Frozen screen edges from (% cold)", "", _c, _s, [0, 100, 50, 0], 0] call _add;
["BUZZ_Whiteout_breath", "CHECKBOX", "Breath vapour", "Cold units breathe out visible vapour, including you in first person.", _c, _s, true, 0] call _add;
["BUZZ_Whiteout_snow", "CHECKBOX", "Falling snow", "Light snow in Freezing zones, more in Whiteout zones, a lot in a Blizzard.", _c, _s, true, 0] call _add;
["BUZZ_Whiteout_shake", "CHECKBOX", "Shivering camera shake", "Your view trembles from the 'Reload slower' threshold up.", _c, _s, false, 0] call _add;

_s = "6. Engine freezing";
["BUZZ_Whiteout_engineOn", "CHECKBOX", "Engines freeze", "Aircraft and ground vehicle engines cut out now and then in Whiteout cold zones and blizzards. Sheltered Areas and Calm Areas protect vehicles.", _c, _s, true] call _add;
["BUZZ_Whiteout_engineMin", "SLIDER", "Freeze: shortest (s)", "Each freeze lasts a random time between the shortest and longest.", _c, _s, [1, 60, 3, 0]] call _add;
["BUZZ_Whiteout_engineMax", "SLIDER", "Freeze: longest (s)", "", _c, _s, [1, 60, 10, 0]] call _add;
["BUZZ_Whiteout_engineGapMin", "SLIDER", "Gap between freezes: shortest (s)", "The engine runs for a random time between the shortest and longest before it freezes again.", _c, _s, [5, 600, 30, 0]] call _add;
["BUZZ_Whiteout_engineGapMax", "SLIDER", "Gap between freezes: longest (s)", "", _c, _s, [5, 600, 60, 0]] call _add;
["BUZZ_Whiteout_engineHeight", "SLIDER", "Height above the zone (m)", "Engines only freeze up to this height above where the zone was placed. 0 = no limit.", _c, _s, [0, 5000, 1000, 0]] call _add;
["BUZZ_Whiteout_engineWarn", "SLIDER", "Warning before a freeze (s)", "The engine sputters and the crew see 'ENGINE ICING' this long before it cuts out. 0 = no warning.", _c, _s, [0, 10, 3, 0]] call _add;
["BUZZ_Whiteout_engineAI", "CHECKBOX", "AI vehicles freeze too", "Off: only vehicles with a player at the controls. AI pilots will often crash.", _c, _s, false] call _add;

// Blizzard fog layer
BUZZ_WO_fnc_fogLayer = compileFinal '
    params ["_zone", "_density"];
    private _ceiling = missionNamespace getVariable ["BUZZ_Blizzard_ceiling", 1000];
    if (_ceiling <= 0) exitWith {[_density, 0, 0]};
    private _base = (getTerrainHeightASL getPosASL _zone) max 0;
    [_density, (14.7 / ((_ceiling - _base) max 100)) min 1, _base]
';

// BLIZZARD
private _b = "BUZZ_Whiteout - Blizzard";
_s = "1. Blizzard";
["BUZZ_Blizzard_enabled", "CHECKBOX", "Enable blizzards", "Master switch for Blizzard zones (Eden module or Zeus). Zeus can also switch it per mission.", _b, _s, true] call _add;
["BUZZ_Blizzard_ceiling", "SLIDER", "Blizzard ceiling (m above sea level)", "The blizzard only reaches up to this altitude, and its fog thins out with height until it is almost gone there. 0 = no limit.", _b, _s, [0, 5000, 1000, 0]] call _add;
["BUZZ_Blizzard_speed", "SLIDER", "Player movement speed", "Players inside a blizzard move at this speed (works with Alternative Running).", _b, _s, [0.3, 1, 0.85, 0, true]] call _add;
["BUZZ_Blizzard_fog", "SLIDER", "Player visibility: fog density", "Players inside a blizzard get this much fog on their own screen only (about 50 m of visibility at the default; higher = less). Restored when they leave.", _b, _s, [0, 1, 0.92, 2]] call _add;
["BUZZ_Blizzard_whitewash", "SLIDER", "Whiteout strength", "How much the blizzard washes a player's view out to a dim grey-blue. Lower is easier on the eyes.", _b, _s, [0, 0.9, 0.35, 0, true]] call _add;
["BUZZ_Blizzard_wind", "SLIDER", "Wind (m/s)", "Steady wind inside a blizzard, on each player's own machine only. Drives the snow drift. Restored when they leave. Above about 10 m/s grass and trees start to glitch; capped at 15. 0 = leave the wind alone.", _b, _s, [0, 15, 9, 0]] call _add;
["BUZZ_Blizzard_sounds", "CHECKBOX", "Storm sounds (Weather Plus)", "Strong wind and gusts inside a blizzard, using Weather Plus sounds when that mod is loaded. Skipped while a Weather Plus snow storm is running.", _b, _s, true] call _add;
["BUZZ_Blizzard_wpStorm", "CHECKBOX", "Weather Plus snow storm", "While a blizzard is active, also run the Weather Plus snow storm (snowfall and drifting snow) when that mod is loaded. Stops when the last blizzard ends.", _b, _s, true, 1] call _add;
_s = "2. AI in a blizzard";
["BUZZ_Blizzard_aiSight", "SLIDER", "AI sight (m, in front)", "AI inside a blizzard (or looking at someone inside one) only see enemies this close, in front of them.", _b, _s, [1, 300, 10, 0]] call _add;
["BUZZ_Blizzard_aiHearing", "SLIDER", "AI hearing (m)", "AI only hear moving enemies this close. Someone sneaking or standing still is only found by sight.", _b, _s, [1, 300, 15, 0]] call _add;
["BUZZ_Blizzard_aiFov", "SLIDER", "AI field of view (degrees)", "What counts as 'in front' for sight.", _b, _s, [30, 360, 120, 0]] call _add;
["BUZZ_Blizzard_aiAim", "SLIDER", "AI aim", "AI aiming accuracy, shake and speed inside a blizzard, compared with normal. Not applied to BX droids.", _b, _s, [0.05, 1, 0.2, 0, true]] call _add;
["BUZZ_Blizzard_bxSight", "SLIDER", "BX droids: sight (m)", "", _b, _s, [1, 300, 20, 0]] call _add;
["BUZZ_Blizzard_bxHearing", "SLIDER", "BX droids: hearing (m)", "", _b, _s, [1, 300, 25, 0]] call _add;
["BUZZ_Blizzard_bxClasses", "EDITBOX", "BX droid classes", "Units of these classes (and their children) use the BX limits.", _b, _s, "WBK_LS_BX", 1, "BUZZ_Blizzard_bxList" call _listSetter] call _add;
["BUZZ_Blizzard_bxExclude", "EDITBOX", "Not BX droids", "Classes that inherit from a BX class but are not droids.", _b, _s, "FST_JARCtrooper", 1, "BUZZ_Blizzard_bxExcludeList" call _listSetter] call _add;

[[
    ["id", "blizzard"], ["prefix", "BUZZ_Blizzard"], ["name", "Blizzard"],
    ["meter", false], ["affectAI", true], ["enabled", "BUZZ_Blizzard_enabled"], ["maxAltitude", "BUZZ_Blizzard_ceiling"],
    ["tiers", [[["key", "BLIZZARD"], ["name", "Blizzard"], ["zeusLabel", "Blizzard"]] call _H]],
    ["zeus", [
        ["category", "BUZZ Whiteout"], ["name", "Blizzard"], ["radius", 300], ["timed", true], ["mapWide", true], ["warning", "Blizzard inbound"],
        ["deconLabel", ""], ["safeLabel", "Calm area (no blizzard)"],
        ["icon", "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa"]
    ] call _H],
    ["onTierChange", {
        params ["_unit", "_def", "_old", "_new"];
        _unit setVariable ["BUZZ_Blizzard_in", _new >= 0, isPlayer _unit];
    }]
] call _H] call BUZZ_Hazards_fnc_register;

// ICE
private _i = "BUZZ_Whiteout - Ice";
_s = "1. Ice";
["BUZZ_Ice_enabled", "CHECKBOX", "Enable ice", "Master switch for Ice zones (Eden module or Zeus). Zeus can also switch it per mission.", _i, _s, true] call _add;
["BUZZ_Ice_affectAI", "CHECKBOX", "AI slip too", "", _i, _s, true] call _add;
["BUZZ_Ice_runChance", "SLIDER", "Slip chance per second running (%)", "A slip drops the unit prone. No damage, and no protection from other damage.", _i, _s, [0, 20, 1, 1]] call _add;
["BUZZ_Ice_sprintChance", "SLIDER", "Slip chance per second sprinting (%)", "", _i, _s, [0, 20, 3, 1]] call _add;
["BUZZ_Ice_slide", "CHECKBOX", "Players slide on ice", "Players keep their momentum on ice and slide to a stop instead of stopping dead.", _i, _s, true] call _add;
["BUZZ_Ice_slideTime", "SLIDER", "Slide time from a sprint (s)", "How long a sprinting player slides before coming to a stop. Running and walking stop sooner.", _i, _s, [0.2, 6, 2, 1]] call _add;

[[
    ["id", "ice"], ["prefix", "BUZZ_Ice"], ["name", "Ice"],
    ["meter", false], ["affectAI", "BUZZ_Ice_affectAI"], ["enabled", "BUZZ_Ice_enabled"],
    ["tiers", [[["key", "ICE"], ["name", "Ice"], ["zeusLabel", "Ice"]] call _H]],
    ["zeus", [
        ["category", "BUZZ Whiteout"], ["name", "Ice"], ["radius", 50],
        ["deconLabel", ""], ["safeLabel", "Gritted area (no ice)"],
        ["icon", "\a3\ui_f\data\igui\cfg\simpletasks\types\walk_ca.paa"]
    ] call _H],
    ["onTierChange", {
        params ["_unit", "_def", "_old", "_new"];
        _unit setVariable ["BUZZ_Ice_in", _new >= 0];
    }],
    ["onUnitTick", {
        params ["_unit", "_def", "_state"];
        if ((_unit getVariable ["BUZZ_Ice_in", false]) isNotEqualTo ((_state get "tier") >= 0)) then {_unit setVariable ["BUZZ_Ice_in", (_state get "tier") >= 0]};
        if ((_state get "tier") < 0) exitWith {};
        private _move = [_unit] call BUZZ_Whiteout_fnc_moveState;
        if (_move > 0) then {
            private _pct = [0, missionNamespace getVariable ["BUZZ_Ice_runChance", 1], missionNamespace getVariable ["BUZZ_Ice_sprintChance", 3]] select _move;
            if (random 100 < _pct * (_state get "dt")) then {[_unit] call BUZZ_Whiteout_fnc_slip};
        };
    }]
] call _H] call BUZZ_Hazards_fnc_register;
