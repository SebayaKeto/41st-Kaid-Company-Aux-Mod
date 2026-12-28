// BUZZ_Whiteout
class CfgPatches {
    class BUZZ_Whiteout_main {
        name = "BUZZ_Whiteout";
        author = "Bees";
        units[] = {"BUZZ_Whiteout_ModuleZone", "BUZZ_Whiteout_ModuleSafeZone", "BUZZ_Whiteout_ModuleDeconZone", "BUZZ_Whiteout_ModuleBlizzard", "BUZZ_Whiteout_ModuleBlizzardCalm", "BUZZ_Whiteout_ModuleIce", "BUZZ_Whiteout_ModuleIceGritted"};
        weapons[] = {"BUZZ_Whiteout_ThermalSensor", "BUZZ_Whiteout_ArmourBattery", "BUZZ_Whiteout_HotCocoa", "BUZZ_Whiteout_ThermogenicStim", "BUZZ_Whiteout_FireKit"};
        requiredVersion = 2.14;
        requiredAddons[] = {
            "BUZZ_Hazards_main",
            "A3_Modules_F",
            "A3_UI_F",
            "3DEN",
            "cba_main",
            "cba_settings",
            "ace_common",
            "ace_interact_menu",
            "ace_interaction",
            "ace_medical_treatment"
        };
    };
};

class Extended_PreInit_EventHandlers {
    class BUZZ_Whiteout_main {
        init = "call compileScript ['\BUZZ_Whiteout\BUZZ_Whiteout_XEH_preInit.sqf']";
    };
};
class Extended_PostInit_EventHandlers {
    class BUZZ_Whiteout_main {
        init = "call compileScript ['\BUZZ_Whiteout\BUZZ_Whiteout_XEH_postInit.sqf']";
    };
};

class CfgFunctions {
    class BUZZ_Whiteout {
        tag = "BUZZ_Whiteout";
        class Cold {
            class applySpeed { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_applySpeed.sqf"; };
            class blizzardAI { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_blizzardAI.sqf"; };
            class blizzardSkills { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_blizzardSkills.sqf"; };
            class blizzardClouds { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_blizzardClouds.sqf"; };
            class blizzardWeather { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_blizzardWeather.sqf"; };
            class bodyText { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_bodyText.sqf"; };
            class breath { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_breath.sqf"; };
            class buildFire { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_buildFire.sqf"; };
            class canBuildFire { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_canBuildFire.sqf"; };
            class canSeeTemp { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_canSeeTemp.sqf"; };
            class category { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_category.sqf"; };
            class clientTick { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_clientTick.sqf"; };
            class collapse { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_collapse.sqf"; };
            class fastTick { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_fastTick.sqf"; };
            class fired { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_fired.sqf"; };
            class freezeWeapon { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_freezeWeapon.sqf"; };
            class thawWeapon { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_thawWeapon.sqf"; };
            class iceSlide { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_iceSlide.sqf"; };
            class isBX { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_isBX.sqf"; };
            class menuText { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_menuText.sqf"; };
            class moveState { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_moveState.sqf"; };
            class putOutFire { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_putOutFire.sqf"; };
            class rate { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_rate.sqf"; };
            class restore { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_restore.sqf"; };
            class rubHands { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_rubHands.sqf"; };
            class scan { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_scan.sqf"; };
            class slip { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_slip.sqf"; };
            class snow { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_snow.sqf"; };
            class tempString { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_tempString.sqf"; };
            class tierChange { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_tierChange.sqf"; };
            class unitTick { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_unitTick.sqf"; };
            class useItem { file = "\BUZZ_Whiteout\functions\BUZZ_Whiteout_fnc_useItem.sqf"; };
        };
    };
};

class CfgFactionClasses {
    class NO_CATEGORY;
    class BUZZ_Whiteout_Modules: NO_CATEGORY {
        displayName = "BUZZ_Whiteout";
    };
};

class CfgSounds {
    class BUZZ_Whiteout_sensor_0 {
        name = "Thermal sensor (chilly)";
        sound[] = {"\BUZZ_Whiteout\sounds\BUZZ_Whiteout_sensor_0.ogg", db+10, 1};
        titles[] = {};
    };
    class BUZZ_Whiteout_sensor_1: BUZZ_Whiteout_sensor_0 {
        name = "Thermal sensor (freezing)";
        sound[] = {"\BUZZ_Whiteout\sounds\BUZZ_Whiteout_sensor_1.ogg", db+10, 1};
    };
    class BUZZ_Whiteout_sensor_2: BUZZ_Whiteout_sensor_0 {
        name = "Thermal sensor (whiteout)";
        sound[] = {"\BUZZ_Whiteout\sounds\BUZZ_Whiteout_sensor_2.ogg", db+10, 1};
    };
    class BUZZ_Whiteout_cough_0: BUZZ_Whiteout_sensor_0 {
        name = "Cold cough 1";
        sound[] = {"\BUZZ_Whiteout\sounds\BUZZ_Whiteout_cough_0.ogg", db+20, 1};
    };
    class BUZZ_Whiteout_cough_1: BUZZ_Whiteout_sensor_0 {
        name = "Cold cough 2";
        sound[] = {"\BUZZ_Whiteout\sounds\BUZZ_Whiteout_cough_1.ogg", db+20, 1};
    };
    class BUZZ_Whiteout_cough_2: BUZZ_Whiteout_sensor_0 {
        name = "Cold cough 3";
        sound[] = {"\BUZZ_Whiteout\sounds\BUZZ_Whiteout_cough_2.ogg", db+20, 1};
    };
    // Engine sputter
    class BUZZ_Whiteout_engine_int: BUZZ_Whiteout_sensor_0 {
        name = "Engine icing (inside)";
        sound[] = {"A3\Sounds_F\vehicles\air\noises\heli_damage_transmission_int_1.wss", db+5, 1};
    };
    class BUZZ_Whiteout_engine_ext: BUZZ_Whiteout_sensor_0 {
        name = "Engine icing (outside)";
        sound[] = {"A3\Sounds_F\vehicles\air\noises\heli_damage_transmission_ext_1.wss", db+10, 1};
    };
};

// Vehicle side panel
class DefaultVehicleSystemsDisplayManagerLeft {
    class Components {
        class BUZZ_Whiteout_MonitorDisplay {
            componentType = "CustomDisplayComponent";
            resource = "RscCustomInfoBUZZ_Whiteout_MonitorLeft";
        };
    };
};
class DefaultVehicleSystemsDisplayManagerRight {
    class Components {
        class BUZZ_Whiteout_MonitorDisplay {
            componentType = "CustomDisplayComponent";
            resource = "RscCustomInfoBUZZ_Whiteout_MonitorRight";
        };
    };
};

// Eden modules
class CfgVehicles {
    class Logic;
    class Module_F: Logic {
        class AttributesBase {
            class Default;
            class Edit;
            class Combo;
            class Checkbox;
            class CheckboxNumber;
            class ModuleDescription;
            class Units;
        };
        class ModuleDescription {
            class AnyBrain;
        };
    };
    class BUZZ_Hazards_ModuleZoneBase: Module_F {
        class AttributeValues;
        class ModuleDescription;
    };

    class BUZZ_Whiteout_ModuleZone: BUZZ_Hazards_ModuleZoneBase {
        scope = 2;
        displayName = "Cold Zone";
        author = "Bees";
        icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa";
        portrait = "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa";
        category = "BUZZ_Whiteout_Modules";
        BUZZ_Hazards_hazard = "cold";

        class Attributes: AttributesBase {
            class Tier: Combo {
                property = "BUZZ_Whiteout_ModuleZone_Tier";
                displayName = "Cold tier";
                tooltip = "Chilly: the right armour and helmet make players immune. About 45 minutes to pass out without them.\nFreezing: about 20 minutes. Breath vapour and light snow.\nWhiteout: about 8 minutes. Heavier snow.\n(Exact values are in Addon Options > BUZZ_Whiteout. Add a Blizzard zone on top for a full storm.)";
                typeName = "NUMBER";
                defaultValue = "1";
                class Values {
                    class Chilly   { name = "Chilly";   value = 0; };
                    class Freezing { name = "Freezing"; value = 1; };
                    class Whiteout { name = "Whiteout"; value = 2; };
                };
            };
            class Condition: Edit {
                property = "BUZZ_Whiteout_ModuleZone_Condition";
                displayName = "Active condition";
                tooltip = "SQF expression, checked every second on every machine. The zone only works while it returns true.\n(_this select 0) is this module.\nExample: missionNamespace getVariable ['storm_started', false]";
                control = "EditCodeMulti3";
                typeName = "STRING";
                defaultValue = """true""";
            };
            class ModuleDescription: ModuleDescription {};
        };
        class ModuleDescription: ModuleDescription {
            description = "Lowers the body temperature of everyone inside the area. Resize the area in Eden, or sync triggers to use their areas. Zeus can see, switch off and delete it.";
        };
    };

    class BUZZ_Whiteout_ModuleSafeZone: BUZZ_Whiteout_ModuleZone {
        displayName = "Sheltered Area";
        icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\defend_ca.paa";
        portrait = "\a3\ui_f\data\igui\cfg\simpletasks\types\defend_ca.paa";
        BUZZ_Hazards_fixedTier = -2;
        class Attributes: AttributesBase {
            class Condition: Edit {
                property = "BUZZ_Whiteout_ModuleSafeZone_Condition";
                displayName = "Active condition";
                tooltip = "SQF expression, checked every second on every machine. The shelter only works while it returns true.\n(_this select 0) is this module.";
                control = "EditCodeMulti3";
                typeName = "STRING";
                defaultValue = """true""";
            };
            class ModuleDescription: ModuleDescription {};
        };
        class ModuleDescription: ModuleDescription {
            description = "No cold reaches anyone inside this area (buildings, caves, bases), whatever zones overlap it.";
        };
    };

    class BUZZ_Whiteout_ModuleDeconZone: BUZZ_Whiteout_ModuleSafeZone {
        displayName = "Heated Area";
        icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\heal_ca.paa";
        portrait = "\a3\ui_f\data\igui\cfg\simpletasks\types\heal_ca.paa";
        BUZZ_Hazards_fixedTier = -1;
        class ModuleDescription: ModuleDescription {
            description = "Shelters like a Sheltered Area and slowly warms people back up, even Hypothermic ones (rate in Addon Options > BUZZ_Whiteout).";
        };
    };

    // Blizzard
    class BUZZ_Whiteout_ModuleBlizzard: BUZZ_Whiteout_ModuleSafeZone {
        displayName = "Blizzard";
        icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa";
        portrait = "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa";
        BUZZ_Hazards_hazard = "blizzard";
        BUZZ_Hazards_fixedTier = 0;
        BUZZ_Hazards_mapWide = 1;
        class Attributes: AttributesBase {
            class Delay: Edit {
                property = "BUZZ_Whiteout_ModuleBlizzard_Delay";
                displayName = "Delay (minutes)";
                tooltip = "Time after the mission starts (or after a synced trigger fires) before the blizzard rolls in. 0 to 15.";
                typeName = "NUMBER";
                defaultValue = "0";
            };
            class Duration: Edit {
                property = "BUZZ_Whiteout_ModuleBlizzard_Duration";
                displayName = "Duration (minutes)";
                tooltip = "How long it lasts once it starts. 0 = until deleted. Up to 15.";
                typeName = "NUMBER";
                defaultValue = "5";
            };
            class Warning: Checkbox {
                property = "BUZZ_Whiteout_ModuleBlizzard_Warning";
                displayName = "Send warning";
                tooltip = "Shows the warning to everyone when the module activates, so the delay is their warning time.";
                typeName = "BOOL";
                defaultValue = "true";
            };
            class WarningText: Edit {
                property = "BUZZ_Whiteout_ModuleBlizzard_WarningText";
                displayName = "Warning message";
                control = "EditMulti3";
                typeName = "STRING";
                defaultValue = """Blizzard inbound""";
            };
            class WarningColour: Combo {
                property = "BUZZ_Whiteout_ModuleBlizzard_WarningColour";
                displayName = "Warning colour";
                typeName = "NUMBER";
                defaultValue = "2";
                class Values {
                    class White  { name = "White";  value = 0; };
                    class Red    { name = "Red";    value = 1; };
                    class Amber  { name = "Amber";  value = 2; };
                    class Yellow { name = "Yellow"; value = 3; };
                    class Blue   { name = "Blue";   value = 4; };
                    class Green  { name = "Green";  value = 5; };
                };
            };
            class Condition: Edit {
                property = "BUZZ_Whiteout_ModuleBlizzard_Condition";
                displayName = "Active condition";
                tooltip = "SQF expression, checked every second on every machine. The blizzard only blows while it returns true.\n(_this select 0) is this module.";
                control = "EditCodeMulti3";
                typeName = "STRING";
                defaultValue = """true""";
            };
            class ModuleDescription: ModuleDescription {};
        };
        class ModuleDescription: ModuleDescription {
            description = "Map-wide blizzard below the blizzard ceiling, with optional delay, duration and warning. Calm Areas stay clear. Players inside see about 50 m and move 15% slower; AI inside (or looking in) only see 10 m ahead and hear 15 m, and aim badly. BX droids 20 m / 25 m. No damage. Zeus can switch it off or delete it.";
        };
    };
    class BUZZ_Whiteout_ModuleBlizzardCalm: BUZZ_Whiteout_ModuleBlizzard {
        displayName = "Calm Area (no blizzard)";
        icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\defend_ca.paa";
        portrait = "\a3\ui_f\data\igui\cfg\simpletasks\types\defend_ca.paa";
        BUZZ_Hazards_fixedTier = -2;
        BUZZ_Hazards_mapWide = 0;
        class Attributes: AttributesBase {
            class Condition: Edit {
                property = "BUZZ_Whiteout_ModuleBlizzardCalm_Condition";
                displayName = "Active condition";
                tooltip = "SQF expression, checked every second on every machine. The calm area only works while it returns true.\n(_this select 0) is this module.";
                control = "EditCodeMulti3";
                typeName = "STRING";
                defaultValue = """true""";
            };
            class ModuleDescription: ModuleDescription {};
        };
        class ModuleDescription: ModuleDescription {
            description = "No blizzard inside this area, whatever Blizzard zones overlap it.";
        };
    };

    // Ice
    class BUZZ_Whiteout_ModuleIce: BUZZ_Whiteout_ModuleSafeZone {
        displayName = "Ice";
        icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\walk_ca.paa";
        portrait = "\a3\ui_f\data\igui\cfg\simpletasks\types\walk_ca.paa";
        BUZZ_Hazards_hazard = "ice";
        BUZZ_Hazards_fixedTier = 0;
        class Attributes: AttributesBase {
            class Condition: Edit {
                property = "BUZZ_Whiteout_ModuleIce_Condition";
                displayName = "Active condition";
                tooltip = "SQF expression, checked every second on every machine. The ice is only slippery while it returns true.\n(_this select 0) is this module.";
                control = "EditCodeMulti3";
                typeName = "STRING";
                defaultValue = """true""";
            };
            class ModuleDescription: ModuleDescription {};
        };
        class ModuleDescription: ModuleDescription {
            description = "Ice: running or sprinting units can slip and fall over (no damage). Chances in Addon Options > BUZZ_Whiteout - Ice. Zeus can switch it off or delete it.";
        };
    };
    class BUZZ_Whiteout_ModuleIceGritted: BUZZ_Whiteout_ModuleIce {
        displayName = "Gritted Area (no ice)";
        icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\defend_ca.paa";
        portrait = "\a3\ui_f\data\igui\cfg\simpletasks\types\defend_ca.paa";
        BUZZ_Hazards_fixedTier = -2;
        class ModuleDescription: ModuleDescription {
            description = "No ice inside this area, whatever Ice zones overlap it.";
        };
    };

    // Side panel and self actions
    class Man;
    class CAManBase: Man {
        class Components {
            class VehicleSystemsDisplayManagerComponentLeft: DefaultVehicleSystemsDisplayManagerLeft {
                class Components: Components {
                    class BUZZ_Whiteout_MonitorDisplay {
                        componentType = "CustomDisplayComponent";
                        resource = "RscCustomInfoBUZZ_Whiteout_MonitorLeft";
                    };
                };
            };
            class VehicleSystemsDisplayManagerComponentRight: DefaultVehicleSystemsDisplayManagerRight {
                class Components: Components {
                    class BUZZ_Whiteout_MonitorDisplay {
                        componentType = "CustomDisplayComponent";
                        resource = "RscCustomInfoBUZZ_Whiteout_MonitorRight";
                    };
                };
            };
        };
        class ACE_SelfActions {
            class BUZZ_Hazards_Main {
                class BUZZ_Whiteout_Cold {
                    displayName = "Cold";
                    condition = "(['cold'] call BUZZ_Hazards_fnc_isOn || {(_player getVariable ['BUZZ_Whiteout_frozenWeapons', []]) isNotEqualTo []})";
                    exceptions[] = {"isNotInside", "isNotSitting"};
                    statement = "";
                    icon = "\BUZZ_Whiteout\data\BUZZ_Whiteout_sensor_ca.paa";
                    class BUZZ_Whiteout_CheckSelf {
                        displayName = "Check Temperature";
                        condition = "true";
                        exceptions[] = {"isNotInside", "isNotSitting"};
                        statement = "[_player, _player, ['cold'] call BUZZ_Hazards_fnc_def] call BUZZ_Whiteout_fnc_scan";
                    };
                    class BUZZ_Whiteout_ClearFrozen {
                        displayName = "Clear Frozen Condensate";
                        condition = "(currentWeapon _player) in (_player getVariable ['BUZZ_Whiteout_frozenWeapons', []])";
                        exceptions[] = {"isNotInside", "isNotSitting"};
                        statement = "[_player, currentWeapon _player] call BUZZ_Whiteout_fnc_thawWeapon";
                    };
                    class BUZZ_Whiteout_RubHands {
                        displayName = "Rub Hands";
                        condition = "alive _player";
                        exceptions[] = {"isNotInside", "isNotSitting"};
                        statement = "[_player] call BUZZ_Whiteout_fnc_rubHands";
                    };
                    class BUZZ_Whiteout_UseBattery {
                        displayName = "Swap Armour Battery";
                        condition = "'BUZZ_Whiteout_ArmourBattery' in (items _player)";
                        exceptions[] = {"isNotInside", "isNotSitting"};
                        statement = "[_player, 'BUZZ_Whiteout_ArmourBattery', 'battery', 4, 'Swapping armour battery...'] call BUZZ_Whiteout_fnc_useItem";
                        icon = "\BUZZ_Whiteout\data\BUZZ_Whiteout_battery_ca.paa";
                    };
                    class BUZZ_Whiteout_DrinkCocoa {
                        displayName = "Drink Hot Cocoa";
                        condition = "'BUZZ_Whiteout_HotCocoa' in (items _player)";
                        exceptions[] = {"isNotInside", "isNotSitting"};
                        statement = "[_player, 'BUZZ_Whiteout_HotCocoa', 'cocoa', 6, 'Drinking hot cocoa...'] call BUZZ_Whiteout_fnc_useItem";
                        icon = "\BUZZ_Whiteout\data\BUZZ_Whiteout_cocoa_ca.paa";
                    };
                    class BUZZ_Whiteout_BuildFire {
                        displayName = "Build Campfire";
                        condition = "[_player] call BUZZ_Whiteout_fnc_canBuildFire";
                        statement = "[_player] call BUZZ_Whiteout_fnc_buildFire";
                    };
                };
            };
        };
    };
};

// Items
class CfgWeapons {
    class ACE_ItemCore;
    class CBA_MiscItem_ItemInfo;

    class BUZZ_Whiteout_ThermalSensor: ACE_ItemCore {
        scope = 2;
        author = "Bees";
        displayName = "Thermal Sensor";
        descriptionShort = "Shows cold zones and the air reading on the info panel ([ / ] keys). Without one the panel only shows your own body, kit and battery timer. Vehicles have one built in.";
        picture = "\BUZZ_Whiteout\data\BUZZ_Whiteout_sensor_ca.paa";
        class ItemInfo: CBA_MiscItem_ItemInfo { mass = 2; };
    };
    class BUZZ_Whiteout_ArmourBattery: ACE_ItemCore {
        scope = 2;
        author = "Bees";
        displayName = "Armour Heating Battery";
        descriptionShort = "Powers the heating elements in your armour for 10 minutes: holds your temperature steady in Chilly and Freezing conditions, halves the cold in a Whiteout, and warms you 1% every 10 s out of the cold. Once Hypothermic it only slows the cold. ACE self-interaction > Environmental Hazards > Cold, or the medical menu (torso).";
        picture = "\BUZZ_Whiteout\data\BUZZ_Whiteout_battery_ca.paa";
        ACE_isMedicalItem = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo { mass = 2; };
    };
    class BUZZ_Whiteout_HotCocoa: ACE_ItemCore {
        scope = 2;
        author = "Bees";
        displayName = "Hot Cocoa";
        descriptionShort = "For 5 minutes: the cold builds 25% slower and you ignore cold movement penalties. ACE self-interaction > Environmental Hazards > Cold, or the medical menu (head).";
        picture = "\BUZZ_Whiteout\data\BUZZ_Whiteout_cocoa_ca.paa";
        ACE_isMedicalItem = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo { mass = 3; };
    };
    class BUZZ_Whiteout_ThermogenicStim: ACE_ItemCore {
        scope = 2;
        author = "Bees";
        displayName = "Thermogenic Stimulant";
        descriptionShort = "Heat-generating stim: clears 35% of the cold over 5 seconds and makes you resist the cold for 10 minutes. Brings people back from Hypothermic. Medics, arm or leg, ACE medical menu.";
        picture = "\BUZZ_Whiteout\data\BUZZ_Whiteout_stim_ca.paa";
        ACE_isMedicalItem = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo { mass = 1; };
    };
    class BUZZ_Whiteout_FireKit: ACE_ItemCore {
        scope = 2;
        author = "Bees";
        displayName = "Fire Starter Kit";
        descriptionShort = "Tinder, fuel tabs and a striker. Engineers and EOD use one to build a campfire: ACE self-interaction > Environmental Hazards > Cold > Build Campfire, then look where you want it. Pack the campfire up to get the kit back.";
        picture = "\A3\Weapons_F\Items\data\UI\gear_Toolkit_CA.paa";
        model = "\A3\Structures_F_EPA\Items\Tools\Matches_F.p3d";
        class ItemInfo: CBA_MiscItem_ItemInfo { mass = 4; };
    };
};

// ACE treatments
class ACE_Medical_Treatment_Actions {
    class Morphine;
    class CheckPulse;

    class BUZZ_Whiteout_Battery: Morphine {
        displayName = "Swap Armour Battery";
        displayNameProgress = "Swapping armour battery...";
        items[] = {"BUZZ_Whiteout_ArmourBattery"};
        allowedSelections[] = {"Body"};
        treatmentTime = 4;
        medicRequired = 0;
        allowSelfTreatment = 1;
        condition = "true";
        callbackSuccess = "BUZZ_Hazards_fnc_aceTreatment";
        sounds[] = {};
        litter[] = {};
    };
    class BUZZ_Whiteout_Cocoa: Morphine {
        displayName = "Give Hot Cocoa";
        displayNameProgress = "Drinking hot cocoa...";
        items[] = {"BUZZ_Whiteout_HotCocoa"};
        allowedSelections[] = {"Head"};
        treatmentTime = 6;
        medicRequired = 0;
        allowSelfTreatment = 1;
        condition = "true";
        callbackSuccess = "BUZZ_Hazards_fnc_aceTreatment";
        sounds[] = {};
        litter[] = {};
    };
    class BUZZ_Whiteout_ThermogenicStim: Morphine {
        displayName = "Inject Thermogenic Stimulant";
        displayNameProgress = "Injecting thermogenic stimulant...";
        items[] = {"BUZZ_Whiteout_ThermogenicStim"};
        allowedSelections[] = {"LeftArm", "RightArm", "LeftLeg", "RightLeg"};
        treatmentTime = "BUZZ_Whiteout_stimTime";
        treatmentTimeTrained = "BUZZ_Whiteout_stimTime";
        medicRequired = "BUZZ_Whiteout_stimMedic";
        treatmentLocations = "BUZZ_Whiteout_stimLocation";
        allowSelfTreatment = "BUZZ_Whiteout_stimSelf";
        condition = "true";
        callbackSuccess = "BUZZ_Hazards_fnc_aceTreatment";
        litter[] = {};
    };
    class BUZZ_Whiteout_CheckTemp: CheckPulse {
        displayName = "Check Body Temperature";
        displayNameProgress = "Checking body temperature...";
        items[] = {};
        treatmentTime = 3;
        medicRequired = 0;
        allowSelfTreatment = 1;
        condition = "true";
        callbackSuccess = "BUZZ_Hazards_fnc_aceScan";
    };
};

// Frozen screen edges
class RscPicture;
class RscTitles {
    class BUZZ_Whiteout_Frost {
        idd = -1;
        duration = 1e+6;
        fadeIn = 0;
        fadeOut = 0;
        movingEnable = 0;
        onLoad = "uiNamespace setVariable ['BUZZ_Whiteout_frostDisplay', _this select 0]";
        class Controls {
            class Frost: RscPicture {
                idc = 1000;
                text = "\BUZZ_Whiteout\data\BUZZ_Whiteout_frost_ca.paa";
                x = "safeZoneX - safeZoneW * 0.075";
                y = "safeZoneY - safeZoneH * 0.075";
                w = "safeZoneW * 1.15";
                h = "safeZoneH * 1.15";
                colorText[] = {1, 1, 1, 1};
            };
        };
    };
};

// Side panel resources
class RscCustomInfoBUZZ_Hazards_MonitorBase;
class RscCustomInfoBUZZ_Whiteout_MonitorLeft: RscCustomInfoBUZZ_Hazards_MonitorBase {
    idd = 31521;
    onLoad = "private _list = uiNamespace getVariable ['BUZZ_Hazards_monitorDisplays', []]; _list pushBackUnique [_this select 0, 'cold']; uiNamespace setVariable ['BUZZ_Hazards_monitorDisplays', _list]; [_this select 0, 'cold'] call BUZZ_Hazards_fnc_monitorOnLoad";
};
class RscCustomInfoBUZZ_Whiteout_MonitorRight: RscCustomInfoBUZZ_Hazards_MonitorBase {
    idd = 31522;
    onLoad = "private _list = uiNamespace getVariable ['BUZZ_Hazards_monitorDisplays', []]; _list pushBackUnique [_this select 0, 'cold']; uiNamespace setVariable ['BUZZ_Hazards_monitorDisplays', _list]; [_this select 0, 'cold'] call BUZZ_Hazards_fnc_monitorOnLoad";
};
