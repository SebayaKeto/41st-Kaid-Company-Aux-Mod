// Hazard zone module base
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
        scope = 0;
        scopeCurator = 0;
        author = "Bees";
        function = "BUZZ_Hazards_fnc_moduleZone";
        functionPriority = 1;
        isGlobal = 2;
        isTriggerActivated = 0;
        isDisposable = 0;
        is3DEN = 0;
        BUZZ_Hazards_hazard = "";

        // Eden area
        canSetArea = 1;
        canSetAreaShape = 1;
        canSetAreaHeight = 1;
        class AttributeValues {
            size3[] = {100, 100, -1};
            isRectangle = 0;
        };

        class ModuleDescription: ModuleDescription {
            description = "Hazard zone. Resize the area in Eden, or sync one or more triggers to the module to use their areas instead.";
            sync[] = {"EmptyDetector"};
            class EmptyDetector {
                description = "Optional. Each synced trigger's area becomes part of this zone (the module's own area is then ignored).";
                displayName = "Trigger area";
                position = 0;
                direction = 0;
                optional = 1;
                duplicate = 1;
            };
        };
    };
    class BUZZ_Hazards_ModuleWarning: Module_F {
        scope = 2;
        scopeCurator = 0;
        displayName = "Warning Message";
        author = "Bees";
        icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa";
        portrait = "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa";
        category = "BUZZ_Hazards_Modules";
        function = "BUZZ_Hazards_fnc_warningModule";
        functionPriority = 1;
        isGlobal = 0;
        isTriggerActivated = 1;
        isDisposable = 1;
        is3DEN = 0;
        class Attributes: AttributesBase {
            class Text: Edit {
                property = "BUZZ_Hazards_ModuleWarning_Text";
                displayName = "Message";
                tooltip = "Shown in the centre of the screen.";
                control = "EditMulti3";
                typeName = "STRING";
                defaultValue = """""";
            };
            class Colour: Combo {
                property = "BUZZ_Hazards_ModuleWarning_Colour";
                displayName = "Colour";
                typeName = "NUMBER";
                defaultValue = "1";
                class Values {
                    class White  { name = "White";  value = 0; };
                    class Red    { name = "Red";    value = 1; };
                    class Amber  { name = "Amber";  value = 2; };
                    class Yellow { name = "Yellow"; value = 3; };
                    class Blue   { name = "Blue";   value = 4; };
                    class Green  { name = "Green";  value = 5; };
                };
            };
            class Delay: Edit {
                property = "BUZZ_Hazards_ModuleWarning_Delay";
                displayName = "Delay (minutes)";
                tooltip = "Time after the mission starts (or after a synced trigger fires) before the message shows. 0 to 15.";
                typeName = "NUMBER";
                defaultValue = "0";
            };
            class Show: Edit {
                property = "BUZZ_Hazards_ModuleWarning_Show";
                displayName = "Shown for (seconds)";
                tooltip = "Time on screen once the message has fully appeared.";
                typeName = "NUMBER";
                defaultValue = "15";
            };
            class Audience: Combo {
                property = "BUZZ_Hazards_ModuleWarning_Audience";
                displayName = "Who sees it";
                typeName = "NUMBER";
                defaultValue = "0";
                class Values {
                    class All    { name = "Everyone";    value = 0; };
                    class West   { name = "BLUFOR";      value = 1; };
                    class East   { name = "OPFOR";       value = 2; };
                    class Indep  { name = "Independent"; value = 3; };
                    class Civ    { name = "Civilian";    value = 4; };
                    class Radius { name = "Players within the radius"; value = 5; };
                };
            };
            class Radius: Edit {
                property = "BUZZ_Hazards_ModuleWarning_Radius";
                displayName = "Radius (m)";
                tooltip = "Only used with 'Players within the radius'.";
                typeName = "NUMBER";
                defaultValue = "500";
            };
            class Sound: Checkbox {
                property = "BUZZ_Hazards_ModuleWarning_Sound";
                displayName = "Alert sound";
                typeName = "BOOL";
                defaultValue = "true";
            };
            class ModuleDescription: ModuleDescription {};
        };
        class ModuleDescription: ModuleDescription {
            description = "Shows a message in the centre of players' screens after an optional delay. Sync a trigger to send it when the trigger fires.";
        };
    };

    // Environmental Hazards self menu
    class Man;
    class CAManBase: Man {
        class ACE_SelfActions {
            class BUZZ_Hazards_Main {
                displayName = "Environmental Hazards";
                condition = "true";
                exceptions[] = {"isNotInside", "isNotSitting"};
                statement = "";
                icon = "\a3\ui_f\data\igui\cfg\simpletasks\types\danger_ca.paa";
            };
        };
    };
};
