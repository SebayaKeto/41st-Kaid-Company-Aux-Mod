// Cold weather medical crate
class CfgPatches {
    class BUZZ_Whiteout_Compat_41st {
        name = "BUZZ_Whiteout 41st Crates";
        author = "Bees";
        units[] = {"FST_ColdWeatherMedicalCrate", "FST_FrozenResupplyCrate"};
        weapons[] = {};
        requiredVersion = 2.14;
        skipWhenMissingDependencies = 1;
        requiredAddons[] = {"BUZZ_Whiteout_main", "41st_Addon"};
    };
};

class CfgVehicles {
    class FST_AmmoCrate;
    class FST_MedicalCrate;
    class FST_ColdWeatherMedicalCrate: FST_MedicalCrate {
        displayName = "[41st] Cold Weather Medical Crate";
        model = "3as\3as_props\crates\models\supply_Large.p3d";
        hiddenSelections[] = {"camo1"};
        hiddenSelectionsTextures[] = {"3AS\3AS_Props\Crates\Data\Supply_Large_Green\Supply_Large_green_co.paa"};
        // Crate contents
        class TransportItems {
            class _xx_IDA_BactaBandage { name = "IDA_BactaBandage"; count = 200; };
            class _xx_ACE_PlasmaIV { name = "ACE_PlasmaIV"; count = 20; };
            class _xx_ACE_PlasmaIV_500 { name = "ACE_PlasmaIV_500"; count = 20; };
            class _xx_IDA_BattleStim { name = "IDA_BattleStim"; count = 50; };
            class _xx_ACE_Adenosine { name = "ACE_Adenosine"; count = 50; };
            class _xx_ACE_Splint { name = "ACE_Splint"; count = 30; };
            class _xx_ACE_tourniquet { name = "ACE_tourniquet"; count = 40; };
            class _xx_IDA_Cauterizer { name = "IDA_Cauterizer"; count = 5; };
            class _xx_FST_Bacta_Tank { name = "FST_Bacta_Tank"; count = 5; };
            class _xx_BUZZ_Whiteout_ThermalSensor { name = "BUZZ_Whiteout_ThermalSensor"; count = 3; };
            class _xx_BUZZ_Whiteout_ArmourBattery { name = "BUZZ_Whiteout_ArmourBattery"; count = 60; };
            class _xx_BUZZ_Whiteout_HotCocoa { name = "BUZZ_Whiteout_HotCocoa"; count = 60; };
            class _xx_BUZZ_Whiteout_ThermogenicStim { name = "BUZZ_Whiteout_ThermogenicStim"; count = 15; };
        };
    };

    // Frozen resupply crate
    class FST_FrozenResupplyCrate: FST_AmmoCrate {
        scope = 2;
        scopeCurator = 2;
        displayName = "[41st] Frozen Resupply Crate";
        model = "3as\3as_props\crates\models\supply_Large.p3d";
        hiddenSelections[] = {"camo1"};
        // Custom texture: \BUZZ_Whiteout\data\BUZZ_Whiteout_crate_co.paa
        hiddenSelectionsTextures[] = {"3AS\3AS_Props\Crates\Data\Supply_Large_Green\Supply_Large_green_co.paa"};
        class TransportMagazines {};
        class TransportWeapons {};
        class TransportBackpacks {};
        class TransportItems {
            class _xx_BUZZ_Whiteout_ThermalSensor { name = "BUZZ_Whiteout_ThermalSensor"; count = 20; };
            class _xx_BUZZ_Whiteout_ArmourBattery { name = "BUZZ_Whiteout_ArmourBattery"; count = 20; };
            class _xx_BUZZ_Whiteout_HotCocoa { name = "BUZZ_Whiteout_HotCocoa"; count = 20; };
            class _xx_BUZZ_Whiteout_ThermogenicStim { name = "BUZZ_Whiteout_ThermogenicStim"; count = 20; };
            class _xx_BUZZ_Whiteout_FireKit { name = "BUZZ_Whiteout_FireKit"; count = 20; };
        };
    };
};
