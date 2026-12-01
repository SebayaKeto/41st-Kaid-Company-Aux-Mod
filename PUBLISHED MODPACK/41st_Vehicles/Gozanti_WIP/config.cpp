// ---- [WIP] Gozanti ----

class CfgPatches
{
    class FST_Gozanti_WIP
    {
        author = "BUZZ";
        requiredVersion = 0.1;
        requiredAddons[] =
        {
            "A3_Armor_F_Beta",
            "cba_main",
            "3AS_Main",
            "3AS_Imperial_Air_Gozanti",
            "FST_Gozanti",
            "41st_Weapons_Vehicle",
            "FST_Ammo",
            "FST_LAAT"
        };
        units[] = {"FST_Gozanti_WIP"};
        weapons[] = {"BUZZ_Goz_Turret", "BUZZ_Goz_TurretRear", "BUZZ_Goz_HeavyTurret", "BUZZ_Goz_Stormfury", "BUZZ_Goz_ProtonTorpedo", "BUZZ_Goz_SmokeScreen"};
    };
};

class CfgFunctions
{
    class BUZZ
    {
        class Gozanti
        {
            class gozInit           { file = "41st_Vehicles\Gozanti_WIP\functions\fnc_gozInit.sqf"; };
            class gozLiftClasses    { file = "41st_Vehicles\Gozanti_WIP\functions\fnc_gozLiftClasses.sqf"; };
            class gozFindCargo      { file = "41st_Vehicles\Gozanti_WIP\functions\fnc_gozFindCargo.sqf"; };
            class gozSlotOffset     { file = "41st_Vehicles\Gozanti_WIP\functions\fnc_gozSlotOffset.sqf"; };
            class gozClampServer    { file = "41st_Vehicles\Gozanti_WIP\functions\fnc_gozClampServer.sqf"; };
            class gozReleaseServer  { file = "41st_Vehicles\Gozanti_WIP\functions\fnc_gozReleaseServer.sqf"; };
            class gozLights         { file = "41st_Vehicles\Gozanti_WIP\functions\fnc_gozLights.sqf"; };
        };
    };
};

class Extended_PreInit_EventHandlers
{
    class FST_Gozanti_WIP
    {
        init = "call compile preprocessFileLineNumbers '\41st_Vehicles\Gozanti_WIP\XEH_preInit.sqf'";
    };
};

class Extended_Init_EventHandlers
{
    class FST_Gozanti_WIP
    {
        class FST_Gozanti_WIP_init
        {
            init = "_this call BUZZ_fnc_gozInit";
        };
    };
};

// ---- Ammo / weapons ----
class CfgAmmo
{
    class SmokeLauncherAmmo;
    class BUZZ_Goz_SmokeScreenAmmo: SmokeLauncherAmmo
    {
        simulation = "shotBullet";
        model = "\A3\weapons_f\empty";
        hit = 0; indirectHit = 0; indirectHitRange = 0;
        timeToLive = 0.2;
        weaponLockSystem = 0;
        cartridge = "";
    };

    class FST_thermal_shell_HP_Green;
    class BUZZ_Goz_HeavyShell: FST_thermal_shell_HP_Green
    {
        indirectHit = 250;
        indirectHitRange = 10;
        explosionEffects = "BombExplosion";
        CraterEffects = "ArtyShellCrater";
    };
};

class CfgMagazines
{
    class VehicleMagazine;

    class BUZZ_Goz_SmokeScreenMag: VehicleMagazine
    {
        scope = 2;
        author = "BUZZ";
        displayName = "[BUZZ] Gozanti Smoke Screen";
        displayNameShort = "Smoke";
        ammo = "BUZZ_Goz_SmokeScreenAmmo";
        count = 5;
        initSpeed = 20;
        tracersEvery = 0;
        nameSound = "";
    };
    class FST_Stormfury_4Rnd_AA_Missile;

    class BUZZ_Goz_Stormfury_16Rnd: FST_Stormfury_4Rnd_AA_Missile
    {
        author = "BUZZ";
        displayName = "[BUZZ] Stormfury HVAA Rack (16)";
        count = 16;
    };

    class BUZZ_Goz_HeavyCoil_10: VehicleMagazine
    {
        scope = 2;
        author = "BUZZ";
        displayName = "[BUZZ] Gozanti Heavy Turret Coil (Green)";
        displayNameShort = "Heavy Coil";
        ammo = "BUZZ_Goz_HeavyShell";
        count = 10;
        initSpeed = 800;
        tracersEvery = 1;
        nameSound = "";
    };

    class FST_1Rnd_Proton_Torpedo;
    class BUZZ_Goz_ProtonTorpedo_2Rnd: FST_1Rnd_Proton_Torpedo
    {
        author = "BUZZ";
        displayName = "[41st] Proton Torpedo x2";
        count = 2;
    };

    class FST_thermal_coil_Ball;
    class BUZZ_Goz_BallCoil: FST_thermal_coil_Ball
    {
        author = "BUZZ";
        initSpeed = 1000;
    };
};

class CfgWeapons
{
    class FST_SmokeLauncher;
    class BUZZ_Goz_SmokeScreen: FST_SmokeLauncher
    {
        author = "BUZZ";
        displayName = "Smoke Screen (360)";
        simulation = "Weapon";
        magazines[] = {"BUZZ_Goz_SmokeScreenMag"};
        reloadTime = 3;
        autoFire = 0;
        canLock = 0;
    };

    class FST_Stormfury_AA_Missile;
    class BUZZ_Goz_Stormfury: FST_Stormfury_AA_Missile
    {
        author = "BUZZ";
        displayName = "[41st] Gozanti Stormfury Rack";
        magazines[] = {"BUZZ_Goz_Stormfury_16Rnd"};
    };

    class FST_Proton_Torpedo_Weapon;
    class BUZZ_Goz_ProtonTorpedo: FST_Proton_Torpedo_Weapon
    {
        author = "BUZZ";
        displayName = "[41st] Gozanti Proton Torpedo Rack";
        magazines[] = {"BUZZ_Goz_ProtonTorpedo_2Rnd"};
    };

    class CannonCore;
    class Cannon_30mm_Plane_CAS_02_F: CannonCore
    {
        class LowROF;
    };
    class FST_LAAT_Ball_Turret: Cannon_30mm_Plane_CAS_02_F
    {
        class LowROF;
    };
    class FST_30mm_Autocannon_LAAT: Cannon_30mm_Plane_CAS_02_F
    {
        class LowROF;
    };

    class BUZZ_Goz_Turret: FST_LAAT_Ball_Turret
    {
        author = "BUZZ";
        displayName = "Gozanti Turret";
        magazines[] = {"BUZZ_Goz_BallCoil"};
        ballisticsComputer = "4 + 2 + 8";
        FCSZeroingDelay = 0.5;
        canLock = 2;
        fireLightDiffuse[] = {0, 1, 0};
    };

    class BUZZ_Goz_TurretRear: BUZZ_Goz_Turret
    {
        cursor = "EmptyCursor";
        cursorAim = "EmptyCursor";
    };

    class BUZZ_Goz_HeavyTurret: FST_30mm_Autocannon_LAAT
    {
        author = "BUZZ";
        displayName = "Gozanti Heavy Turret";
        ballisticsComputer = "4 + 2 + 8";
        FCSZeroingDelay = 0.5;
        canLock = 2;
        magazines[] = {"BUZZ_Goz_HeavyCoil_10"};
        reloadTime = 0.5;
        magazineReloadTime = 12;
        fireLightDiffuse[] = {0, 1, 0};
        class LowROF: LowROF
        {
            reloadTime = 0.5;
            magazineReloadTime = 12;
            autoFire = 1;
            burst = 1;
            class BaseSoundModeType;
            class StandardSound: BaseSoundModeType
            {
                begin1[] = {"\41st_weapons\Vehicle\Sounds\FST_30mm_cannon.ogg", 3.1622777, 0.6, 2000};
                begin2[] = {"\41st_weapons\Vehicle\Sounds\FST_30mm_cannon.ogg", 3.1622777, 0.61, 2000};
                begin3[] = {"\41st_weapons\Vehicle\Sounds\FST_30mm_cannon.ogg", 3.1622777, 0.59, 2000};
                begin4[] = {"\41st_weapons\Vehicle\Sounds\FST_30mm_cannon.ogg", 3.1622777, 0.605, 2000};
                begin5[] = {"\41st_weapons\Vehicle\Sounds\FST_30mm_cannon.ogg", 3.1622777, 0.595, 2000};
                soundBegin[] = {"begin1", 0.2, "begin2", 0.2, "begin3", 0.2, "begin4", 0.2, "begin5", 0.2};
            };
        };
    };
};

// ---- Vehicle ----
class SensorTemplatePassiveRadar;
class SensorTemplateAntiRadiation;
class SensorTemplateActiveRadar;
class SensorTemplateIR;
class SensorTemplateVisual;
class SensorTemplateMan;
class SensorTemplateLaser;
class SensorTemplateNV;
class SensorTemplateDataLink;
class DefaultVehicleSystemsDisplayManagerLeft
{
    class components;
};
class DefaultVehicleSystemsDisplayManagerRight
{
    class components;
};

class CfgVehicles
{
    class Air;
    class Plane: Air
    {
        class ACE_Actions
        {
            class ACE_MainActions;
        };
        class ACE_SelfActions;
    };
    class Plane_Base_F: Plane {};
    class Plane_Fighter_03_base_F: Plane_Base_F
    {
        class HitPoints;
    };
    class 3AS_Gozanti_Base_F: Plane_Fighter_03_base_F
    {
        class Turrets
        {
            class MainTurret;
            class MainTurretRear;
            class MainTurretUnder;
        };
        class HitPoints: HitPoints
        {
            class HitHull;
            class HitEngine;
            class HitFuel;
        };
        class AnimationSources;
        class UserActions;
        class Components;
    };

    class FST_Gozanti_WIP: 3AS_Gozanti_Base_F
    {
        author = "BUZZ";
        displayName = "[WIP] Gozanti";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "FST_Faction";
        editorSubcategory = "FST_Air_Vehicle";
        vehicleClass = "";
        crew = "FST_Pilot_P1";
        typicalCargo[] = {"FST_Pilot_P1"};
        cost = 100000000;
        camouflage = 45;
        audible = 13;
        radarTargetSize = 1.82;
        irTargetSize = 1.82;
        visualTargetSize = 1.5;
        threat[] = {0.9, 1, 1};


        // ---- Durability ----
        armor = 1000;
        armorStructural = 5;
        explosionShielding = 3;
        class HitPoints: HitPoints
        {
            class HitHull: HitHull
            {
                armor = 2;
                explosionShielding = 3;
                minimalHit = 0.01;
            };
            class HitEngine: HitEngine
            {
                explosionShielding = 3;
                minimalHit = 0.01;
            };
            class HitFuel: HitFuel
            {
                explosionShielding = 3;
                minimalHit = 0.02;
            };
        };

        // ---- Flight model ----
        driverCanEject = 1;
        maxSpeed = 950;
        acceleration = 2600;
        maxOmega = 7500;
        throttleToThrustLogFactor = 1;
        thrustCoef[] = {1.3, 1.35, 1.4, 1.45, 1.75, 2.1, 2.4, 1.9, 1.5, 1.2, 0.6, 0.1, 0, 0, 0};

        elevatorSensitivity = 3;
        elevatorControlsSensitivityCoef = 3;
        aileronSensitivity = 1.05;
        aileronControlsSensitivityCoef = 2.25;
        aileronCoef[] = {0.4, 0.6, 0.85, 0.85, 1.0, 0.98, 0.94};
        rudderCoef[] = {4.36, 5.38, 5.38, 7.72, 7.4, 5.38, 2.68};
        rudderInfluence = 0.9;
        rudderControlsSensitivityCoef = 4;

        draconicTorqueXCoef = 4.5;
        draconicTorqueYCoef[] = {0.4, 0.5, 0.55, 0.8, 1.6, 2.8, 2.7, 2.65, 2.55, 2.5, 2.2, 2.0, 1.8, 1.55, 1.2, 0.4};
        draconicForceXCoef = 12;

        airBrake = 1;
        airBrakeFrictionCoef = 15;
        VTOLYawInfluence = 12;

        // ---- Pilot weapons + countermeasures ----
        weapons[] =
        {
            "CMFlareLauncher",
            "BUZZ_Goz_Stormfury",
            "BUZZ_Goz_ProtonTorpedo",
            "BUZZ_Goz_SmokeScreen",
            "Laserdesignator_pilotCamera"
        };
        magazines[] =
        {
            "Laserbatteries",
            "240Rnd_CMFlare_Chaff_Magazine", "240Rnd_CMFlare_Chaff_Magazine",
            "240Rnd_CMFlare_Chaff_Magazine", "240Rnd_CMFlare_Chaff_Magazine",
            "240Rnd_CMFlare_Chaff_Magazine", "240Rnd_CMFlare_Chaff_Magazine",
            "240Rnd_CMFlare_Chaff_Magazine", "240Rnd_CMFlare_Chaff_Magazine",
            "BUZZ_Goz_Stormfury_16Rnd",
            "BUZZ_Goz_ProtonTorpedo_2Rnd",
            "BUZZ_Goz_SmokeScreenMag"
        };
        smokeLauncherOnTurret = 0;
        smokeLauncherAngle = 360;
        smokeLauncherGrenadeCount = 36;
        smokeLauncherVelocity = 40;

        // ---- Look ----
        hiddenSelections[] = {"camo", "camo1", "camo2", "camo3", "camo4", "camo5", "camo6"};
        hiddenSelectionsTextures[] =
        {
            "41st_Vehicles\Gozanti\Data\FST_Gozanti_Camo_co.paa",
            "3AS\3AS_Imperial_Air\Gozanti\data\Gozanti_Int_co.paa",
            "41st_Vehicles\Gozanti\Data\FST_Gozanti_Camo2_co.paa",
            "3AS\3AS_Imperial_Air\Gozanti\data\Camo3_co.paa",
            "3AS\3AS_Imperial_Air\Gozanti\data\Camo4_co.paa",
            "3AS\3AS_Imperial_Air\Gozanti\data\Camo5_co.paa",
            "3AS\3AS_Imperial_Air\Gozanti\data\Camo6_co.paa"
        };
        textureList[] = {};

        // ---- Heavy lift ----
        class Components: Components
        {
            #include "sensors_arc170.hpp"
        };

        class UserActions: UserActions
        {
            class BUZZ_Searchlight0
            {
                displayName = "Toggle Searchlight";
                displayNameDefault = "Toggle Searchlight";
                textToolTip = "Toggle Searchlight";
                position = "pilotview";
                showWindow = 0;
                radius = 100;
                priority = 2;
                onlyForPlayer = 1;
                shortcut = "headlights";
                condition = "alive this && {player == this turretUnit [0]}";
                statement = "this setVariable ['BUZZ_goz_light0', !(this getVariable ['BUZZ_goz_light0', false]), true];";
            };
            class BUZZ_Searchlight1
            {
                displayName = "Toggle Searchlight";
                displayNameDefault = "Toggle Searchlight";
                textToolTip = "Toggle Searchlight";
                position = "pilotview";
                showWindow = 0;
                radius = 100;
                priority = 2;
                onlyForPlayer = 1;
                shortcut = "headlights";
                condition = "alive this && {player == this turretUnit [1]}";
                statement = "this setVariable ['BUZZ_goz_light1', !(this getVariable ['BUZZ_goz_light1', false]), true];";
            };
            class BUZZ_Searchlight2
            {
                displayName = "Toggle Searchlight";
                displayNameDefault = "Toggle Searchlight";
                textToolTip = "Toggle Searchlight";
                position = "pilotview";
                showWindow = 0;
                radius = 100;
                priority = 2;
                onlyForPlayer = 1;
                shortcut = "headlights";
                condition = "alive this && {player == this turretUnit [2]}";
                statement = "this setVariable ['BUZZ_goz_light2', !(this getVariable ['BUZZ_goz_light2', false]), true];";
            };
            class BUZZ_LoadCargo
            {
                userActionID = 6;
                displayName = "Load Vehicle";
                displayNameDefault = "Load Vehicle";
                textToolTip = "Load Vehicle";
                position = "pilotview";
                showWindow = 0;
                radius = 100;
                priority = 1;
                onlyForPlayer = 0;
                condition = "player == currentPilot this && {count (this getVariable ['BUZZ_goz_cargo', []]) < BUZZ_Goz_maxCargo} && {!isNull ([this] call BUZZ_fnc_gozFindCargo)}";
                statement = "[this, [this] call BUZZ_fnc_gozFindCargo] remoteExecCall ['BUZZ_fnc_gozClampServer', 2];";
            };
            class BUZZ_UnloadCargo
            {
                userActionID = 7;
                displayName = "Unload Vehicles";
                displayNameDefault = "Unload Vehicles";
                textToolTip = "Unload Vehicles";
                position = "pilotview";
                showWindow = 0;
                radius = 100;
                priority = 3;
                onlyForPlayer = 0;
                condition = "player == currentPilot this && {count (this getVariable ['BUZZ_goz_cargo', []]) > 0}";
                statement = "[this, 'all'] remoteExecCall ['BUZZ_fnc_gozReleaseServer', 2];";
            };
            class BUZZ_PilotRampOpen
            {
                displayName = "Open Ramp";
                displayNameDefault = "Open Ramp";
                textToolTip = "Open Ramp";
                position = "pilotview";
                showWindow = 0;
                radius = 100;
                priority = 4;
                onlyForPlayer = 0;
                condition = "player == currentPilot this && {this animationSourcePhase 'ramp' < 1}";
                statement = "this animateSource ['ramp', 2];";
            };
            class BUZZ_PilotRampClose: BUZZ_PilotRampOpen
            {
                displayName = "Close Ramp";
                displayNameDefault = "Close Ramp";
                textToolTip = "Close Ramp";
                condition = "player == currentPilot this && {this animationSourcePhase 'ramp' > 1}";
                statement = "this animateSource ['ramp', 0];";
            };
        };

        // ---- Turrets ----
        class Turrets: Turrets
        {
            class MainTurret: MainTurret
            {
                minElev = -10;
                commanding = -1;
                primaryGunner = 0;
                primaryObserver = 0;
                maxHorizontalRotSpeed = 3;
                maxVerticalRotSpeed = 2;
                memoryPointGun[] = {"usti hlavne L", "usti hlavne R"};
                gunBeg = "usti hlavne L";
                gunEnd = "konec hlavne L";
                weapons[] = {"BUZZ_Goz_HeavyTurret", "BUZZ_Goz_Turret", "Laserdesignator_pilotCamera"};
                magazines[] =
                {
                    "BUZZ_Goz_HeavyCoil_10", "BUZZ_Goz_HeavyCoil_10",
                    "BUZZ_Goz_HeavyCoil_10", "BUZZ_Goz_HeavyCoil_10",
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "Laserbatteries"
                };
                class Components
                {
                    #include "panels.hpp"
                    #include "sensors_arc170.hpp"
                };
            };
            class MainTurretRear: MainTurretRear
            {
                minElev = -12;
                commanding = -2;
                primaryGunner = 0;
                primaryObserver = 0;
                maxHorizontalRotSpeed = 3;
                maxVerticalRotSpeed = 2;
                weapons[] = {"BUZZ_Goz_Turret", "Laserdesignator_pilotCamera"};
                magazines[] =
                {
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "Laserbatteries"
                };
                class Components
                {
                    #include "sensors_arc170.hpp"
                };
            };
            class MainTurretUnder: MainTurretUnder
            {
                minElev = -90;
                commanding = -3;
                primaryGunner = 0;
                primaryObserver = 0;
                maxHorizontalRotSpeed = 3;
                maxVerticalRotSpeed = 2;
                weapons[] = {"BUZZ_Goz_Turret", "Laserdesignator_pilotCamera"};
                magazines[] =
                {
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "BUZZ_Goz_BallCoil", "BUZZ_Goz_BallCoil",
                    "Laserbatteries"
                };
                class Components
                {
                    #include "sensors_arc170.hpp"
                };
            };
        };
    };
};
