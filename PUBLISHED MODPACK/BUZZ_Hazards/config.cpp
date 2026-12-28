// BUZZ_Hazards
class CfgPatches {
    class BUZZ_Hazards_main {
        name = "BUZZ_Hazards";
        author = "Bees";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {
            "A3_Modules_F",
            "A3_UI_F",
            "3DEN",
            "cba_main",
            "cba_settings",
            "ace_common",
            "ace_interact_menu",
            "ace_medical_treatment"
        };
    };
};

class Extended_PreInit_EventHandlers {
    class BUZZ_Hazards_main {
        init = "call compileScript ['\BUZZ_Hazards\BUZZ_Hazards_XEH_preInit.sqf']";
    };
};
class Extended_PostInit_EventHandlers {
    class BUZZ_Hazards_main {
        init = "call compileScript ['\BUZZ_Hazards\BUZZ_Hazards_XEH_postInit.sqf']";
    };
};

class CfgFactionClasses {
    class NO_CATEGORY;
    class BUZZ_Hazards_Modules: NO_CATEGORY {
        displayName = "BUZZ Hazards";
    };
};

#include "BUZZ_Hazards_CfgFunctions.hpp"
#include "BUZZ_Hazards_CfgVehicles.hpp"
#include "BUZZ_Hazards_ACE_Medical_Treatment_Actions.hpp"
#include "BUZZ_Hazards_RscInGameUI.hpp"
