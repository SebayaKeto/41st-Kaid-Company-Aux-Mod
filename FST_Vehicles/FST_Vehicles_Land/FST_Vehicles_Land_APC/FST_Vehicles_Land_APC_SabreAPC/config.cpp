
#include "Sounds\FST_Vehicles_Land_APC_SabreAPC_Sounds.hpp"

// Runtime dependencies for the Sabre vehicle class and its mounted weapons.
class CfgPatches
{
	class FST_Vehicles_Land_SabreAPC
	{
		requiredAddons[]=
		{
			"FST_Common",
			"FST_Core",
			"FST_Vehicles_Weapons",
			"A3_Armor_F_Gamma",
			"cba_main"
		};
		requiredVersion=0.1;
		units[]=
		{
			"FST_Vehicle_Land_SabreAPC"
		};
		weapons[]={};
	};
};
class SensorTemplatePassiveRadar;
class SensorTemplateAntiRadiation;
class SensorTemplateActiveRadar;
class SensorTemplateIR;
class SensorTemplateVisual;
class SensorTemplateMan;
class SensorTemplateLaser;
class SensorTemplateNV;
class SensorTemplateDataLink;
class RscText;
class DefaultVehicleSystemsDisplayManagerLeft
{
	class components;
};
class DefaultVehicleSystemsDisplayManagerRight
{
	class components;
};
class VehicleSystemsTemplateLeftDriver: DefaultVehicleSystemsDisplayManagerLeft
{
	class components;
};
class VehicleSystemsTemplateRightDriver: DefaultVehicleSystemsDisplayManagerRight
{
	class components;
};
class VehicleSystemsTemplateLeftCommander: DefaultVehicleSystemsDisplayManagerLeft
{
	class components;
};
class VehicleSystemsTemplateRightCommander: DefaultVehicleSystemsDisplayManagerRight
{
	class components;
};
class VehicleSystemsTemplateLeftGunner: DefaultVehicleSystemsDisplayManagerLeft
{
	class components;
};
class VehicleSystemsTemplateRightGunner: DefaultVehicleSystemsDisplayManagerRight
{
	class components;
};
class DefaultEventHandlers;
class WeaponFireGun;
class WeaponCloudsGun;
class WeaponFireMGun;
class WeaponCloudsMGun;
class RCWSOptics;
class Optics_Armored;
class Optics_Commander_01: Optics_Armored
{
	class Wide;
	class Medium;
	class Narrow;
};
class Optics_Gunner_APC_01: Optics_Armored
{
	class Wide;
	class Medium;
	class Narrow;
};
class Optics_Gunner_MBT_01: Optics_Armored
{
	class Wide;
	class Medium;
	class Narrow;
};
// Persistent in-vehicle armor display; populated by fn_showSabreArmorStatus.sqf.
class RscTitles
{
	class FST_SabreArmorPriority: RscText
	{
		text="PRIORITY: NONE";
		x="safeZoneX + safeZoneW - 0.4875";
		y="safeZoneY + safeZoneH - 0.675";
		w=0.4125;
		h=0.024;
		sizeEx=0.027;
		colorText[]={0.68,0.75,0.8,0.95};
	};
	class FST_SabreArmorHeader: RscText
	{
		text="SABRE // ARMOR MATRIX // RAIDER APC";
		x="safeZoneX + safeZoneW - 0.4875";
		y="safeZoneY + safeZoneH - 0.5175";
		w=0.4125;
		h=0.033;
		sizeEx=0.042;
		colorText[]={0.38,0.82,1,1};
	};
	class FST_SabreArmorSystemStatus: FST_SabreArmorPriority
	{
		w=0.4125;
		h=0.021;
		sizeEx=0.024;
		colorText[]={0.42,1,0.62,1};
	};
	class FST_SabreVehicleZone: RscText
	{
		text="";
		colorBackground[]={0.12,0.8,0.2,0.9};
	};
	class FST_SabreZoneLabel: FST_SabreArmorHeader
	{
		w=0.105;
		h=0.024;
		sizeEx=0.027;
		colorText[]={0.75,0.84,0.88,0.95};
	};
	class FST_SabreZoneValue: FST_SabreZoneLabel
	{
		w=0.078;
		style=1;
		sizeEx=0.0285;
		colorText[]={0.98,0.98,0.98,1};
	};
	class FST_SabreArmorReadout: FST_SabreArmorHeader
	{
		text="FWD / PORT / STBD / AFT";
		x="safeZoneX + safeZoneW - 0.4875";
		y="safeZoneY + safeZoneH - 0.1095";
		w=0.285;
		h=0.018;
		sizeEx=0.021;
		colorText[]={0.34,0.55,0.65,0.85};
	};
	class FST_SabreArmorStatus
	{
		idd=-1;
		duration=1e+011;
		fadeIn=0;
		fadeOut=0;
		onLoad="uiNamespace setVariable ['FST_SabreArmorStatus', _this select 0]";
		class controls
		{
			class ArmorPanel: RscText
			{
				idc=7098;
				x="safeZoneX + safeZoneW - 0.5175";
				y="safeZoneY + safeZoneH - 0.705";
				w=0.4725;
				h=0.585;
				colorBackground[]={0.01,0.018,0.024,0.86};
			};
			class ArmorPriority: FST_SabreArmorPriority
			{
				idc=7128;
			};
			class ArmorRepair: FST_SabreArmorPriority
			{
				idc=7129;
				text="REPAIR: NOT REQUIRED";
				y="safeZoneY + safeZoneH - 0.6465";
			};
			class ArmorSystemsHeader: FST_SabreArmorPriority
			{
				text="SYSTEMS // LIVE STATUS";
				y="safeZoneY + safeZoneH - 0.618";
				h=0.018;
				sizeEx=0.021;
				colorText[]={0.34,0.55,0.65,0.9};
			};
			class MobilityStatus: FST_SabreArmorSystemStatus
			{
				idc=7130;
				text="MOB  L 100%  R 100%";
				y="safeZoneY + safeZoneH - 0.591";
			};
			class PowerStatus: FST_SabreArmorSystemStatus
			{
				idc=7131;
				text="PWR  ENG 100%  FUEL 100%";
				y="safeZoneY + safeZoneH - 0.5655";
			};
			class WeaponStatus: FST_SabreArmorSystemStatus
			{
				idc=7132;
				text="WPN  TUR 100%  GUN 100%";
				y="safeZoneY + safeZoneH - 0.54";
			};
			class ArmorRole: FST_SabreArmorPriority
			{
				idc=7133;
				text="CREW ROLE: DRIVER";
				y="safeZoneY + safeZoneH - 0.7005";
				h=0.018;
				sizeEx=0.021;
				colorText[]={0.34,0.55,0.65,0.9};
			};
			class ArmorHeader: FST_SabreArmorHeader
			{
				idc=7099;
			};
			class ArmorSubHeader: FST_SabreArmorHeader
			{
				text="TACTICAL DAMAGE TELEMETRY";
				y="safeZoneY + safeZoneH - 0.489";
				h=0.021;
				sizeEx=0.024;
				colorText[]={0.34,0.55,0.65,0.9};
			};
			class ArmorRule: FST_SabreArmorHeader
			{
				text="";
				y="safeZoneY + safeZoneH - 0.4635";
				h=0.0045;
				colorBackground[]={0.22,0.67,0.9,0.65};
			};
			class IntegrityLabel: FST_SabreArmorHeader
			{
				idc=7108;
				text="HULL INTEGRITY";
				y="safeZoneY + safeZoneH - 0.441";
				w=0.2475;
				h=0.027;
				sizeEx=0.033;
				colorText[]={0.68,0.75,0.8,0.95};
			};
			class IntegrityValue: IntegrityLabel
			{
				idc=7126;
				text="100%";
				x="safeZoneX + safeZoneW - 0.24";
				w=0.165;
				style=1;
				sizeEx=0.0375;
				colorText[]={0.42,1,0.62,1};
			};
			class FrontStatus: FST_SabreVehicleZone
			{
				idc=7101;
				x="safeZoneX + safeZoneW - 0.3525";
				y="safeZoneY + safeZoneH - 0.393";
				w=0.1425;
				h=0.0525;
			};
			class HullStatus: FST_SabreVehicleZone
			{
				idc=7109;
				x="safeZoneX + safeZoneW - 0.3375";
				y="safeZoneY + safeZoneH - 0.333";
				w=0.1125;
				h=0.123;
			};
			class LeftStatus: FST_SabreVehicleZone
			{
				idc=7103;
				x="safeZoneX + safeZoneW - 0.4125";
				y="safeZoneY + safeZoneH - 0.3255";
				w=0.0675;
				h=0.135;
			};
			class RightStatus: LeftStatus
			{
				idc=7105;
				x="safeZoneX + safeZoneW - 0.2175";
			};
			class RearStatus: FrontStatus
			{
				idc=7107;
				y="safeZoneY + safeZoneH - 0.2025";
			};
			class FrontLabel: FST_SabreZoneLabel
			{
				idc=7100;
				text="FRONT";
				x="safeZoneX + safeZoneW - 0.333";
				y="safeZoneY + safeZoneH - 0.4185";
			};
			class LeftLabel: FST_SabreZoneLabel
			{
				idc=7102;
				text="L";
				x="safeZoneX + safeZoneW - 0.435";
				y="safeZoneY + safeZoneH - 0.282";
			};
			class RightLabel: LeftLabel
			{
				idc=7104;
				text="R";
				x="safeZoneX + safeZoneW - 0.1875";
			};
			class RearLabel: FrontLabel
			{
				idc=7106;
				text="REAR";
				y="safeZoneY + safeZoneH - 0.174";
			};
			class FrontValue: FST_SabreZoneValue
			{
				idc=7122;
				x="safeZoneX + safeZoneW - 0.168";
				y="safeZoneY + safeZoneH - 0.3795";
			};
			class LeftValue: FrontValue
			{
				idc=7123;
				y="safeZoneY + safeZoneH - 0.327";
			};
			class RightValue: LeftValue
			{
				idc=7124;
				y="safeZoneY + safeZoneH - 0.282";
			};
			class RearValue: RightValue
			{
				idc=7125;
				y="safeZoneY + safeZoneH - 0.2295";
			};
			class ArmorStateLabel: IntegrityLabel
			{
				text="COMBAT STATE";
				y="safeZoneY + safeZoneH - 0.141";
			};
			class ArmorStateValue: IntegrityValue
			{
				idc=7127;
				text="NOMINAL";
				y="safeZoneY + safeZoneH - 0.141";
				colorText[]={0.42,1,0.62,1};
			};
			class ArmorReadout: FST_SabreArmorReadout
			{};
			class ArmorSignal: FST_SabreArmorReadout
			{
				text="[ LIVE TELEMETRY ]";
				x="safeZoneX + safeZoneW - 0.255";
				w=0.18;
				style=1;
				colorText[]={0.35,0.95,0.74,0.9};
			};
			class VehicleCrosshair: FST_SabreVehicleZone
			{
				text="";
				x="safeZoneX + safeZoneW - 0.285";
				y="safeZoneY + safeZoneH - 0.378";
				w=0.0075;
				h=0.213;
				colorBackground[]={0.5,0.85,1,0.24};
			};
			class VehicleCrosshairHorizontal: VehicleCrosshair
			{
				x="safeZoneX + safeZoneW - 0.4425";
				y="safeZoneY + safeZoneH - 0.3";
				w=0.3225;
				h=0.0045;
			};
			class LowHullBorderTop: FST_SabreVehicleZone
			{
				idc=7110;
				x="safeZoneX + safeZoneW - 0.525";
				y="safeZoneY + safeZoneH - 0.555";
				w=0.4875;
				h=0.0075;
				colorBackground[]={1,0.02,0.02,0};
			};
			class LowHullBorderBottom: LowHullBorderTop
			{
				idc=7111;
				y="safeZoneY + safeZoneH - 0.1125";
			};
			class LowHullBorderLeft: LowHullBorderTop
			{
				idc=7112;
				w=0.0075;
				h=0.4425;
			};
			class LowHullBorderRight: LowHullBorderLeft
			{
				idc=7113;
				x="safeZoneX + safeZoneW - 0.045";
			};
			class LowHullMidTop: LowHullBorderTop
			{
				idc=7114;
				x="safeZoneX + safeZoneW - 0.5175";
				y="safeZoneY + safeZoneH - 0.5475";
				w=0.4725;
				h=0.0045;
			};
			class LowHullMidBottom: LowHullMidTop
			{
				idc=7115;
				y="safeZoneY + safeZoneH - 0.12";
			};
			class LowHullMidLeft: LowHullMidTop
			{
				idc=7116;
				w=0.0045;
				h=0.4275;
			};
			class LowHullMidRight: LowHullMidLeft
			{
				idc=7117;
				x="safeZoneX + safeZoneW - 0.0525";
			};
			class LowHullInnerTop: LowHullMidTop
			{
				idc=7118;
				x="safeZoneX + safeZoneW - 0.51";
				y="safeZoneY + safeZoneH - 0.54";
				w=0.4575;
				h=0.003;
			};
			class LowHullInnerBottom: LowHullInnerTop
			{
				idc=7119;
				y="safeZoneY + safeZoneH - 0.1245";
			};
			class LowHullInnerLeft: LowHullInnerTop
			{
				idc=7120;
				w=0.003;
				h=0.4155;
			};
			class LowHullInnerRight: LowHullInnerLeft
			{
				idc=7121;
				x="safeZoneX + safeZoneW - 0.057";
			};
		};
	};
};
class CfgVehicles
{
	class LandVehicle;
	class Tank: LandVehicle
	{
		class NewTurret;
		class Sounds;
		class HitPoints;
		class ACE_SelfActions;
	};
	class Tank_F: Tank
	{
		class Turrets
		{
			class MainTurret: NewTurret
			{
				class Turrets
				{
					class CommanderOptics;
				};
			};
		};
		class Components;
		class AnimationSources;
		class ViewPilot;
		class CargoTurret;
		class ViewOptics;
		class ViewGunner;
		class ViewCargo;
		class HeadLimits;
		class ACE_SelfActions: ACE_SelfActions{};
		class HitPoints: HitPoints
		{
			class HitHull;
			class HitEngine;
			class HitLTrack;
			class HitRTrack;
			class HitFuel;
		};
		class Sounds: Sounds
		{
			class Engine;
			class Movement;
		};
	};
	class FST_Vehicle_Land_Base: Tank_F
	{
		// Third-party airlift integration.
		tas_canBlift = 1;
		tas_liftVars = "[[[[-10, 0, -6]] ], [0], [0]]";
		// Can be picked up under a LAAT by the FST carry framework (CfgFST_LAATCarry).
		FST_laatCarryable = 1;
		// Shared TankX chassis, mobility, and presentation settings for Sabre variants.
		author="Maldova";
		mapSize=35.0001;
		simulation="tankX";
		mass=80000;
		fuelCapacity=80;
		brakeIdleSpeed=0.95;
		maxSpeed=85;
		normalSpeedForwardCoef=0.58;
		slowSpeedForwardCoef=0.24;
		engineMOI=14;
		dampingRateFullThrottle=0.35;
		dampingRateZeroThrottleClutchEngaged=1.15;
		dampingRateZeroThrottleClutchDisengaged=0.9;
		enginePower=2150;
		maxOmega=345.57501;
		minOmega=146.608;
		redRpm=7500;
		idleRpm=850;
		peakTorque=35000;
		// Engine-speed and torque samples; retain the ratio form when retuning targets.
		torqueCurve[]=
		{
			{0,0},

			{
				"(1600/2640)",
				"(2750/2850)"
			},

			{
				"(1800/2640)",
				"(2925/2850)"
			},

			{
				"(1900/2640)",
				"(3000/2850)"
			},

			{
				"(2000/2640)",
				"(2950/2850)"
			},

			{
				"(2200/2640)",
				"(2875/2850)"
			},

			{
				"(2400/2640)",
				"(2725/2850)"
			},

			{
				"(2640/2640)",
				"(2475/2850)"
			}
		};
		thrustDelay=0.7;
		clutchStrength=170;
		latency=0.45;
		switchTime=0;
		changeGearType="rpmratio";
		changeGearOmegaRatios[]={1,0.42424199,0.45454499,0.33333299,0.939394,0.42424199,0.909091,0.63636398,0.84848499,0.66666698,1,0.66666698};
		class complexGearbox
		{
			GearboxRatios[]=
			{
				"R2",
				-5.5,
				"N",
				0,
				"D1",
				4.6999998,
				"D2",
				3.5,
				"D3",
				2.5999999,
				"D4",
				2,
				"D5",
				1.5,
				"D6",
				1.125,
				"D7",
				0.85000002
			};
			TransmissionRatios[]=
			{
				"High",
				5.5
			};
			gearBoxMode="auto";
			moveOffGear=1;
			driveString="D";
			neutralString="N";
			reverseString="R";
			transmissionDelay=0.25;
		};
		antiRollbarForceCoef=24;
		antiRollbarForceLimit=70;
		antiRollbarSpeedMin=3;
		antiRollbarSpeedMax=65;
		steerAheadSimul=0.30000001;
		steerAheadPlan=0.40000001;
		turnCoef=3.9;
		tankTurnForce=480000;
		tankTurnForceAngMinSpd=0.7;
		tankTurnForceAngSpd=0.7;
		accelAidForceCoef=0.35;
		accelAidForceYOffset=0;
		accelAidForceSpd=0.9;
		class Sounds
		{
			class EngineOnExt
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineOn.ogg",2,1,600};
				frequency = "0.85 + ((rpm / 2640) factor[(0 / 2640),(850 / 2640)]) * 0.15";
				volume = "engineOn*camPos*((rpm / 2640) factor[(0 / 2640),(300 / 2640)])*((rpm / 2640) factor[(850 / 2640),(650 / 2640)])";
			};
			class EngineOnInt
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineOn.ogg",1.4,1};
				frequency = "0.78 + ((rpm / 2640) factor[(0 / 2640),(850 / 2640)]) * 0.12";
				volume = "0.7*engineOn*(1-camPos)*((rpm / 2640) factor[(0 / 2640),(300 / 2640)])*((rpm / 2640) factor[(850 / 2640),(650 / 2640)])";
			};
			class EngineOffExt
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineOff.ogg",2,1,600};
				frequency = "0.90 + ((rpm / 2640) factor[(0 / 2640),(850 / 2640)]) * 0.10";
				volume = "(1-engineOn)*camPos*((rpm / 2640) factor[(0 / 2640),(700 / 2640)])";
			};
			class EngineOffInt
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineOff.ogg",1.4,1};
				frequency = "0.80 + ((rpm / 2640) factor[(0 / 2640),(850 / 2640)]) * 0.10";
				volume = "0.7*(1-engineOn)*(1-camPos)*((rpm / 2640) factor[(0 / 2640),(700 / 2640)])";
			};
			class Idle_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",2.4,1,480};
				frequency = "0.95 + ((rpm/ 2640) factor[(400/ 2640),(900/ 2640)])*0.05";
				volume = "engineOn*camPos*(((rpm/ 2640) factor[(100/ 2640),(200/ 2640)]) * ((rpm/ 2640) factor[(900/ 2640),(700/ 2640)]))";
			};
			class Engine
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",2.2,1,550};
				frequency = "0.98 + ((rpm/ 2640) factor[(700/ 2640),(1100/ 2640)])*0.05";
				volume = "engineOn*camPos*(((rpm/ 2640) factor[(705/ 2640),(850/ 2640)]) * ((rpm/ 2640) factor[(1100 / 2640),(950/ 2640)]))";
			};
			class Engine1_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",2.8,1,550};
				frequency = "1.01 + ((rpm/ 2640) factor[(950/ 2640),(1400/ 2640)])*0.05";
				volume = "engineOn*camPos*(((rpm/ 2640) factor[(900/ 2640),(1050/ 2640)]) * ((rpm/ 2640) factor[(1400/ 2640),(1200/ 2640)]))";
			};
			class Engine2_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.04 + ((rpm/ 2640) factor[(1200/ 2640),(1700/ 2640)])*0.05";
				volume = "engineOn*camPos*(((rpm/ 2640) factor[(1170/ 2640),(1380/ 2640)]) * ((rpm/ 2640) factor[(1700/ 2640),(1500/ 2640)]))";
			};
			class Engine3_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.07 + ((rpm/ 2640) factor[(1500/ 2640),(2100/ 2640)])*0.05";
				volume = "engineOn*camPos*(((rpm/ 2640) factor[(1500/ 2640),(1670/ 2640)]) * ((rpm/ 2640) factor[(2100/ 2640),(1800/ 2640)]))";
			};
			class Engine4_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.10 + ((rpm/ 2640) factor[(1800/ 2640),(2300/ 2640)])*0.05";
				volume = "engineOn*camPos*(((rpm/ 2640) factor[(1780/ 2640),(2060/ 2640)]) * ((rpm/ 2640) factor[(2450/ 2640),(2200/ 2640)]))";
			};
			class Engine5_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.125 + ((rpm/ 2640) factor[(2100/ 2640),(2640/ 2640)])*0.05";
				volume = "engineOn*camPos*((rpm/ 2640) factor[(2150/ 2640),(2500/ 2640)])";
			};
			class IdleThrust
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",5.6,1,550};
				frequency = "0.95 + ((rpm/ 2640) factor[(400/ 2640),(900/ 2640)])*0.05";
				volume = "engineOn*camPos*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(100/ 2640),(200/ 2640)]) * ((rpm/ 2640) factor[(900/ 2640),(700/ 2640)]))";
			};
			class EngineThrust
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "0.98 + ((rpm/ 2640) factor[(700/ 2640),(1100/ 2640)])*0.05";
				volume = "engineOn*camPos*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(705/ 2640),(850/ 2640)]) * ((rpm/ 2640) factor[(1100 / 2640),(950/ 2640)]))";
			};
			class Engine1_Thrust_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.01 + ((rpm/ 2640) factor[(950/ 2640),(1400/ 2640)])*0.05";
				volume = "engineOn*camPos*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(900/ 2640),(1050/ 2640)]) * ((rpm/ 2640) factor[(1400/ 2640),(1200/ 2640)]))";
			};
			class Engine2_Thrust_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.04 + ((rpm/ 2640) factor[(1200/ 2640),(1700/ 2640)])*0.05";
				volume = "engineOn*camPos*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(1170/ 2640),(1380/ 2640)]) * ((rpm/ 2640) factor[(1700/ 2640),(1500/ 2640)]))";
			};
			class Engine3_Thrust_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.07 + ((rpm/ 2640) factor[(1500/ 2640),(2100/ 2640)])*0.05";
				volume = "engineOn*camPos*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(1500/ 2640),(1670/ 2640)]) * ((rpm/ 2640) factor[(2100/ 2640),(1800/ 2640)]))";
			};
			class Engine4_Thrust_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.10 + ((rpm/ 2640) factor[(1800/ 2640),(2300/ 2640)])*0.05";
				volume = "engineOn*camPos*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(1780/ 2640),(2060/ 2640)]) * ((rpm/ 2640) factor[(2450/ 2640),(2200/ 2640)]))";
			};
			class Engine5_Thrust_ext
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdle.ogg",3,1,550};
				frequency = "1.125 + ((rpm/ 2640) factor[(2100/ 2640),(2640/ 2640)])*0.05";
				volume = "engineOn*camPos*(0.4+(0.6*(thrust factor[0.1,1])))*((rpm/ 2640) factor[(2150/ 2640),(2500/ 2640)])";
			};
			class Idle_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",3.3,1};
				frequency = "0.95 + ((rpm/ 2640) factor[(400/ 2640),(900/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(((rpm/ 2640) factor[(100/ 2640),(200/ 2640)]) * ((rpm/ 2640) factor[(900/ 2640),(700/ 2640)]))";
			};
			class Engine_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2,1};
				frequency = "0.98 + ((rpm/ 2640) factor[(700/ 2640),(1100/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(((rpm/ 2640) factor[(705/ 2640),(850/ 2640)]) * ((rpm/ 2640) factor[(1100 / 2640),(950/ 2640)]))";
			};
			class Engine1_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2,1};
				frequency = "1.01 + ((rpm/ 2640) factor[(950/ 2640),(1400/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(((rpm/ 2640) factor[(900/ 2640),(1050/ 2640)]) * ((rpm/ 2640) factor[(1400/ 2640),(1200/ 2640)]))";
			};
			class Engine2_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2,1};
				frequency = "1.04 + ((rpm/ 2640) factor[(1200/ 2640),(1700/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(((rpm/ 2640) factor[(1170/ 2640),(1380/ 2640)]) * ((rpm/ 2640) factor[(1700/ 2640),(1500/ 2640)]))";
			};
			class Engine3_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2,1};
				frequency = "1.07 + ((rpm/ 2640) factor[(1500/ 2640),(2100/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(((rpm/ 2640) factor[(1500/ 2640),(1670/ 2640)]) * ((rpm/ 2640) factor[(2100/ 2640),(1800/ 2640)]))";
			};
			class Engine4_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2.2,1};
				frequency = "1.10 + ((rpm/ 2640) factor[(1800/ 2640),(2300/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(((rpm/ 2640) factor[(1780/ 2640),(2060/ 2640)]) * ((rpm/ 2640) factor[(2450/ 2640),(2200/ 2640)]))";
			};
			class Engine5_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2.5,1};
				frequency = "1.125 + ((rpm/ 2640) factor[(2100/ 2640),(2640/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*((rpm/ 2640) factor[(2150/ 2640),(2500/ 2640)])";
			};
			class IdleThrust_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2.5,1};
				frequency = "0.95 + ((rpm/ 2640) factor[(400/ 2640),(900/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(100/ 2640),(200/ 2640)]) * ((rpm/ 2640) factor[(900/ 2640),(700/ 2640)]))";
			};
			class EngineThrust_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2,1};
				frequency = "0.98 + ((rpm/ 2640) factor[(700/ 2640),(1100/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(705/ 2640),(850/ 2640)]) * ((rpm/ 2640) factor[(1100 / 2640),(950/ 2640)]))";
			};
			class Engine1_Thrust_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2,1};
				frequency = "1.01 + ((rpm/ 2640) factor[(950/ 2640),(1400/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(900/ 2640),(1050/ 2640)]) * ((rpm/ 2640) factor[(1400/ 2640),(1200/ 2640)]))";
			};
			class Engine2_Thrust_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",2,1};
				frequency = "1.04 + ((rpm/ 2640) factor[(1200/ 2640),(1700/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(1170/ 2640),(1380/ 2640)]) * ((rpm/ 2640) factor[(1700/ 2640),(1500/ 2640)]))";
			};
			class Engine3_Thrust_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",4,1};
				frequency = "1.07 + ((rpm/ 2640) factor[(1500/ 2640),(2100/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(1500/ 2640),(1670/ 2640)]) * ((rpm/ 2640) factor[(2100/ 2640),(1800/ 2640)]))";
			};
			class Engine4_Thrust_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",4.48808,1};
				frequency = "1.10 + ((rpm/ 2640) factor[(1800/ 2640),(2300/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(0.4+(0.6*(thrust factor[0.1,1])))*(((rpm/ 2640) factor[(1780/ 2640),(2060/ 2640)]) * ((rpm/ 2640) factor[(2450/ 2640),(2200/ 2640)]))";
			};
			class Engine5_Thrust_int
			{
				sound[] = {"FST\FST_Sounds\Weapons\TX180_EngineIdleInternal.ogg",5.0357,1};
				frequency = "1.125 + ((rpm/ 2640) factor[(2100/ 2640),(2640/ 2640)])*0.05";
				volume = "engineOn*(1-camPos)*(0.4+(0.6*(thrust factor[0.1,1])))*((rpm/ 2640) factor[(2150/ 2640),(2500/ 2640)])";
			};
			class NoiseInt
			{
				sound[] = {"A3\sounds_f\vehicles\armor\noises\noise_tank_int_1",0.501187,1};
				frequency = "1";
				volume = "(1-camPos)*(angVelocity max 0.04)*(speed factor[4, 15])";
			};
			class NoiseExt
			{
				sound[] = {"A3\sounds_f\vehicles\armor\noises\noise_tank_ext_1",0.891251,1,50};
				frequency = "1";
				volume = "camPos*(angVelocity max 0.04)*(speed factor[4, 15])";
			};
			class ThreadsOutH0
			{
				sound[] = {"",0.398107,1,140};
				frequency = "1";
				volume = "engineOn*camPos*(1-grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-0) max 0)/ 60),(((-5) max 5)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-15) max 15)/ 60),(((-10) max 10)/ 60)]))";
			};
			class ThreadsOutH1
			{
				sound[] = {"",0.446684,1,160};
				frequency = "1";
				volume = "engineOn*camPos*(1-grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-10) max 10)/ 60),(((-15) max 15)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-30) max 30)/ 60),(((-25) max 25)/ 60)]))";
			};
			class ThreadsOutH2
			{
				sound[] = {"",0.501187,1,180};
				frequency = "1";
				volume = "engineOn*camPos*(1-grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-25) max 25)/ 60),(((-30) max 30)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-45) max 45)/ 60),(((-40) max 40)/ 60)]))";
			};
			class ThreadsOutH3
			{
				sound[] = {"",0.562341,1,200};
				frequency = "1";
				volume = "engineOn*camPos*(1-grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-40) max 40)/ 60),(((-45) max 45)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-55) max 55)/ 60),(((-50) max 50)/ 60)]))";
			};
			class ThreadsOutH4
			{
				sound[] = {"",0.562341,1,220};
				frequency = "1";
				volume = "engineOn*camPos*(1-grass)*((((-speed*3.6) max speed*3.6)/ 60) factor[(((-49) max 49)/ 60),(((-53) max 53)/ 60)])";
			};
			class ThreadsOutS0
			{
				sound[] = {"",0.316228,1,120};
				frequency = "1";
				volume = "engineOn*(camPos)*(grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-0) max 0)/ 60),(((-5) max 5)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-15) max 15)/ 60),(((-10) max 10)/ 60)]))";
			};
			class ThreadsOutS1
			{
				sound[] = {"",0.354813,1,140};
				frequency = "1";
				volume = "engineOn*(camPos)*(grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-10) max 10)/ 60),(((-15) max 15)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-30) max 30)/ 60),(((-25) max 25)/ 60)]))";
			};
			class ThreadsOutS2
			{
				sound[] = {"",0.398107,1,160};
				frequency = "1";
				volume = "engineOn*(camPos)*(grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-25) max 25)/ 60),(((-30) max 30)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-45) max 45)/ 60),(((-40) max 40)/ 60)]))";
			};
			class ThreadsOutS3
			{
				sound[] = {"",0.446684,1,180};
				frequency = "1";
				volume = "engineOn*(camPos)*(grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-40) max 40)/ 60),(((-45) max 45)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-55) max 55)/ 60),(((-50) max 50)/ 60)]))";
			};
			class ThreadsOutS4
			{
				sound[] = {"",0.501187,1,200};
				frequency = "1";
				volume = "engineOn*(camPos)*(grass)*((((-speed*3.6) max speed*3.6)/ 60) factor[(((-49) max 49)/ 60),(((-53) max 53)/ 60)])";
			};
			class ThreadsInH0
			{
				sound[] = {"",0.251189,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*(1-grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-0) max 0)/ 60),(((-5) max 5)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-15) max 15)/ 60),(((-10) max 10)/ 60)]))";
			};
			class ThreadsInH1
			{
				sound[] = {"",0.281838,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*(1-grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-10) max 10)/ 60),(((-15) max 15)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-30) max 30)/ 60),(((-25) max 25)/ 60)]))";
			};
			class ThreadsInH2
			{
				sound[] = {"",0.316228,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*(1-grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-25) max 25)/ 60),(((-30) max 30)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-45) max 45)/ 60),(((-40) max 40)/ 60)]))";
			};
			class ThreadsInH3
			{
				sound[] = {"",0.354813,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*(1-grass)*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-40) max 40)/ 60),(((-45) max 45)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-55) max 55)/ 60),(((-50) max 50)/ 60)]))";
			};
			class ThreadsInH4
			{
				sound[] = {"",0.398107,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*(1-grass)*((((-speed*3.6) max speed*3.6)/ 60) factor[(((-49) max 49)/ 60),(((-53) max 53)/ 60)])";
			};
			class ThreadsInS0
			{
				sound[] = {"",0.316228,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*grass*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-0) max 0)/ 60),(((-5) max 5)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-15) max 15)/ 60),(((-10) max 10)/ 60)]))";
			};
			class ThreadsInS1
			{
				sound[] = {"",0.316228,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*grass*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-10) max 10)/ 60),(((-15) max 15)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-30) max 30)/ 60),(((-25) max 25)/ 60)]))";
			};
			class ThreadsInS2
			{
				sound[] = {"",0.354813,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*grass*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-25) max 25)/ 60),(((-30) max 30)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-45) max 45)/ 60),(((-40) max 40)/ 60)]))";
			};
			class ThreadsInS3
			{
				sound[] = {"",0.354813,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*grass*(((((-speed*3.6) max speed*3.6)/ 60) factor[(((-40) max 40)/ 60),(((-45) max 45)/ 60)]) * ((((-speed*3.6) max speed*3.6)/ 60) factor[(((-55) max 55)/ 60),(((-50) max 50)/ 60)]))";
			};
			class ThreadsInS4
			{
				sound[] = {"",0.398107,1};
				frequency = "1";
				volume = "engineOn*(1-camPos)*grass*((((-speed*3.6) max speed*3.6)/ 60) factor[(((-49) max 49)/ 60),(((-53) max 53)/ 60)])";
			};
		};
		class Wheels
		{
			class L2
			{
				boneName = "wheel_podkolol1";
				center = "wheel_1_2_axis";
				boundary = "wheel_1_2_bound";
				suspTravelDirection[] = {0,-1,0};
				damping = 180;
				steering = 0;
				side = "left";
				weight = 100;
				mass = 180;
				MOI = 12;
				latStiffX = 100;
				latStiffY = 1600;
				longitudinalStiffnessPerUnitGravity = 65000;
				maxBrakeTorque = 900;
				sprungMass = -1;
				springStrength = 28000;
				springDamperRate = 48000;
				dampingRate = 16;
				dampingRateInAir = 700;
				dampingRateDamaged = 8;
				dampingRateDestroyed = 400;
				maxDroop = 0.04;
				maxCompression = 0.04;
				frictionVsSlipGraph[]=
				{
					{0,2.0},
					{0.1,2.5},
					{0.8,2.05}
				};
			};
			class L3: L2
			{
				boneName = "wheel_podkolol2";
				center = "wheel_1_3_axis";
				boundary = "wheel_1_3_bound";
			};
			class L4: L2
			{
				boneName = "wheel_podkolol3";
				center = "wheel_1_4_axis";
				boundary = "wheel_1_4_bound";
				maxBrakeTorque = 400;
			};
			class L5: L2
			{
				boneName = "wheel_podkolol4";
				center = "wheel_1_5_axis";
				boundary = "wheel_1_5_bound";
				maxBrakeTorque = 400;
			};
			class L6: L2
			{
				boneName = "wheel_podkolol5";
				center = "wheel_1_6_axis";
				boundary = "wheel_1_6_bound";
				maxBrakeTorque = 200;
			};
			class L7: L2
			{
				boneName = "wheel_podkolol6";
				center = "wheel_1_7_axis";
				boundary = "wheel_1_7_bound";
				maxBrakeTorque = 200;
			};
			class R2: L2
			{
				boneName = "wheel_podkolop1";
				center = "wheel_2_2_axis";
				boundary = "wheel_2_2_bound";
				side = "right";
				latStiffY = 1600;
				longitudinalStiffnessPerUnitGravity = 65000;
				frictionVsSlipGraph[]=
				{
					{0,2.0},
					{0.1,2.5},
					{0.8,2.05}
				};
			};
			class R3: R2
			{
				boneName = "wheel_podkolop2";
				center = "wheel_2_3_axis";
				boundary = "wheel_2_3_bound";
			};
			class R4: R2
			{
				boneName = "wheel_podkolop3";
				center = "wheel_2_4_axis";
				boundary = "wheel_2_4_bound";
				maxBrakeTorque = 400;
			};
			class R5: R2
			{
				boneName = "wheel_podkolop4";
				center = "wheel_2_5_axis";
				boundary = "wheel_2_5_bound";
				maxBrakeTorque = 400;
			};
			class R6: R2
			{
				boneName = "wheel_podkolop5";
				center = "wheel_2_6_axis";
				boundary = "wheel_2_6_bound";
				maxBrakeTorque = 200;
			};
			class R7: R2
			{
				boneName = "wheel_podkolop6";
				center = "wheel_2_7_axis";
				boundary = "wheel_2_7_bound";
				maxBrakeTorque = 200;
			};
		};
		editorcategory="FST_Catagory_Vehicles_Land";
		editorSubcategory="FST_Catagory_Vehicles_Land_APC";
		scope=0;
		hasCommander=1;
		commanderCanSee=31;
		commanderForceOptics=0;
		memoryPointDriverOptics[]={"driverview"};
		driverOpticsModel="\A3\weapons_f\reticle\optics_empty";
		driverForceOptics=0;
		driverInfoPanelCameraPos="driverview";
		driverLeftHandAnimName="drivewheel";
		driverRightHandAnimName="drivewheel";
		driverLeftLegAnimName="pedal_brake";
		driverRightLegAnimName="pedal_thrust";
		viewDriverShadowAmb=0.5;
		viewDriverShadowDiff=0.050000001;
		// Standard passenger seats use interior model proxies 4-9; the named Infantry Commander seat uses proxy 23.
		transportSoldier=6;
		cargoProxyIndexes[]={4,5,6,7,8,9};
		memoryPointsGetInDriver="pos driver";
		memoryPointsGetInDriverDir="pos driver dir";
		memoryPointsGetInCargo="pos driver";
		memoryPointsGetInCargoDir="pos driver dir";
		getInAction="GetInLow";
		getOutAction="GetOutLow";
		cargoGetInAction[]=
		{
			"GetInLow"
		};
		cargoGetOutAction[]=
		{
			"GetOutLow"
		};
		cargoAction[]=
		{
			"passenger_apc_narrow_generic01",
			"passenger_apc_narrow_generic02",
			"passenger_apc_narrow_generic03",
			"passenger_apc_narrow_generic01",
			"passenger_apc_narrow_generic02",
			"passenger_apc_narrow_generic03"
		};
		maxFordingDepth=8;
		waterResistance=9.9999997e-005;
		waterDamageEngine=0;
		LODDriverTurnedin=1100;
		LODDriverTurnedOut=0;
		LODDriverOpticsIn=1202;
		driverAction="Driver_MBT_03_cannon_F_out";
		driverInAction="Driver_MBT_03_cannon_F_in";
		extCameraPosition[]={0,3,-11};
		forceHideDriver=1;
		forceHideCargo=0;
		viewDriverInExternal=1;
		class ViewOptics: ViewOptics
		{
			visionMode[]=
			{
				"Normal",
				"NVG"
			};
			initFov=0.25;
			minFov=0.15000001;
			maxFov=0.25;
		};
		class ViewPilot: ViewPilot
		{
			initAngleX=-3;
			initAngleY=0;
			initFov=0.89999998;
			minFov=0.25;
			maxFov=1.25;
			minAngleX=-75;
			maxAngleX=75;
			minAngleY=-150;
			maxAngleY=150;
			minMoveX=0;
			maxMoveX=0;
			minMoveY=-0.075000003;
			maxMoveY=0.075000003;
			minMoveZ=-0.075000003;
			maxMoveZ=0.1;
		};
		armor=600;
		armorLights=1.2;
		armorStructural=4;
		// Baseline closed-vehicle crew protection; the playable Sabre locks this to 1.
		crewExplosionProtection=0.99989998;
		damageResistance=0.0054700002;
		cost=2500000;
		crewVulnerable=0;
		epeImpulseDamageCoef=5;
		waterPPInVehicle=0;
		canFloat=1;
		waterResistanceCoef=0.00025;
		waterLeakiness=0;
		waterSpeedFactor=1.25;
		waterAngularDampingCoef=0.35;
		waterLinearDampingCoefX=0.08;
		waterLinearDampingCoefY=0.12;
		engineShiftY=0.8;
		wheelCircumference=2.1500001;
		tracksSpeed=1.4;
		model="FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\FST_Vehicles_Land_APC_SabreAPC_Model.p3d";
		picture="FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Icons\FST_Vehicles_Land_APC_SabreAPC_EditorPreview.jpg";
		Icon="FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Icons\FST_Vehicles_Land_APC_SabreAPC_Icon.paa";
		memoryPointTaskMarker="TaskMarker_1_pos";
		hideWeaponsDriver=1;
		hideWeaponsCargo=0;
		weapons[]={"SmokeLauncher"};
		memoryPointGun="SmokeMuzzle";
		memoryPointGunDir="SmokeMuzzleDir";
		magazines[]={"SmokeLauncherMag","SmokeLauncherMag","SmokeLauncherMag","SmokeLauncherMag","SmokeLauncherMag","SmokeLauncherMag"};
		// Selection names and armor components must remain synchronized with the model hit geometry.
		class HitPoints: HitPoints
		{
			class HitFrontArmor: HitHull
			{
				armor=2.5;
				material=-1;
				armorComponent="FrontArmor";
				name="hit_front_armor";
				displayName="$STR_FST_SABER_APC_HIT_FRONT_ARMOR";
				visual="Armor_FrontSide";
				passThrough=0.2;
				minimalHit=0.08;
				explosionShielding=0.8;
				radius=0.30000001;
			};
			class HitFrontArmorNOpen: HitHull
			{
				armor=6;
				material=-1;
				armorComponent="FrontArmorNOpen";
				name="hit_front_armornopen";
				displayName="$STR_FST_SABER_APC_HIT_FRONT_ARMOR_OPEN";
				visual="-";
				passThrough=0.01;
				minimalHit=0.08;
				explosionShielding=1;
				radius=0.30000001;
			};
			class HitLSideArmor: HitHull
			{
				armor=2;
				material=-1;
				armorComponent="LSideArmor";
				name="hit_lside_armor";
				displayName="$STR_FST_SABER_APC_HIT_LEFT_ARMOR";
				visual="Armor_LeftSide";
				passThrough=0.35;
				minimalHit=0.08;
				explosionShielding=0.7;
				radius=0.30000001;
			};
			class HitRSideArmor: HitHull
			{
				armor=2;
				material=-1;
				armorComponent="RSideArmor";
				name="hit_rside_armor";
				displayName="$STR_FST_SABER_APC_HIT_RIGHT_ARMOR";
				visual="Armor_RightSide";
				passThrough=0.35;
				minimalHit=0.08;
				explosionShielding=0.7;
				radius=0.30000001;
			};
			class HitRearArmor: HitHull
			{
				armor=1.25;
				material=-1;
				armorComponent="RearArmor";
				name="hit_rear_armor";
				displayName="$STR_FST_SABER_APC_HIT_REAR_ARMOR";
				visual="-";
				passThrough=0.55;
				minimalHit=0.08;
				explosionShielding=0.55;
				radius=0.30000001;
			};
			class HitBottomArmor: HitHull
			{
				armor=1.125;
				material=-1;
				armorComponent="BottomArmor";
				name="hit_bottom_armor";
				displayName="$STR_FST_SABER_APC_HIT_BOTTOM_ARMOR";
				visual="-";
				passThrough=0.8;
				minimalHit=0.08;
				explosionShielding=0.19;
				radius=0.30000001;
			};
			class HitEngine: HitEngine
			{
				armor=1.25;
				material=-1;
				armorComponent="hit_engine";
				name="hit_engine_point";
				displayName="$STR_FST_SABER_APC_HIT_ENGINE";
				visual="-";
				passThrough=0.2;
				minimalHit=0.2;
				explosionShielding=0.3;
				radius=0.30000001;
			};
			class HitFuel: HitFuel
			{
				armor=1.1;
				material=-1;
				armorComponent="hit_fuel";
				name="hit_fuel_point";
				displayName="$STR_FST_SABER_APC_HIT_FUEL";
				visual="fuel_tank";
				passThrough=0.1;
				minimalHit=0.1;
				explosionShielding=0.4;
				radius=0.30000001;
			};
			class HitRearDoor: HitHull
			{
				armor=1.2;
				material=-1;
				armorComponent="RearDoorArmor";
				name="hit_rear_door";
				displayName="$STR_FST_SABER_APC_HIT_REAR_DOOR";
				visual="Door";
				passThrough=0.4;
				minimalHit=0.08;
				explosionShielding=0.4;
				radius=0.25;
			};
			class HitLTrack: HitLTrack
			{
				armor = 1.25;
				material = -1;
				armorComponent = "LeftTrackArmor";
				name = "hit_trackl_point";
				displayName = "$STR_FST_SABER_APC_HIT_LEFT_TRACK";
				visual = "track_l";
				passThrough = 0.2;
				minimalHit = 0.08;
				explosionShielding = 0.8;
				radius = 0.5;
			};
			class HitRTrack: HitRTrack
			{
				armor = 1.25;
				material = -1;
				armorComponent = "RightTrackArmor";
				name = "hit_trackr_point";
				displayName = "$STR_FST_SABER_APC_HIT_RIGHT_TRACK";
				visual = "track_r";
				passThrough = 0.2;
				minimalHit = 0.08;
				explosionShielding = 0.8;
				radius = 0.5;
			};
		};
		animationSourceHatch="main_hatch_rotate";
		class Exhausts
		{
			class Exhaust1
			{
				position="exhaust_1_pos";
				direction="exhaust_1_dir";
				effect="ExhaustsEffectAMV";
			};
			class Exhaust2
			{
				position="exhaust_2_pos";
				direction="exhaust_2_dir";
				effect="ExhaustsEffectAMV";
			};
		};
		class Reflectors
		{
			class DriverLongBeam
			{
				color[]={1900,1300,950};
				ambient[]={5,5,5};
				position="Emissive_03";
				direction="Emissive_03_Dir";
				hitpoint="Emissive_03";
				selection="Emissive_03";
				size=1;
				innerAngle=12;
				outerAngle=30;
				coneFadeCoef=10;
				intensity=6;
				useFlare=1;
				dayLight=0;
				flareSize=1;
				class Attenuation
				{
					start=1;
					constant=0;
					linear=0;
					quadratic=0.1;
					hardLimitStart=75;
					hardLimitEnd=180;
				};
			};
			class DriverLeft: DriverLongBeam
			{
				position="Emissive_04";
				direction="Emissive_04_Dir";
				hitpoint="Emissive_04";
				selection="Emissive_04";
				innerAngle=60;
				outerAngle=120;
				intensity=2;
				class Attenuation
				{
					start=1;
					constant=0;
					linear=0;
					quadratic=0.2;
					hardLimitStart=35;
					hardLimitEnd=90;
				};
			};
			class DriverRight: DriverLeft
			{
				position="Emissive_05";
				direction="Emissive_05_Dir";
				hitpoint="Emissive_05";
				selection="Emissive_05";
			};
		};
		aggregateReflectors[]=
		{
			{
				"DriverLongBeam",
				"DriverLeft",
				"DriverRight"
			}
		};
		insideSoundCoef=0.89999998;
		threat[]={0.80000001,1,0.30000001};
		TFAR_hasIntercom=1;
		TFAR_defaultIntercomSlot=2;
		class ACE_SelfActions: ACE_SelfActions
		{
			class TFAR_IntercomChannel
			{
				displayName="$STR_tfar_core_Intercom_ACESelfAction_Name";
				condition="true";
				statement="";
				icon="";
				class TFAR_IntercomChannel_disabled
				{
					displayName="Disabled";
					condition="_vehicle = vehicle ACE_Player; _intercom = _vehicle getVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],-2]; if (_intercom == -2) then {_intercom = _vehicle getVariable ['TFAR_defaultIntercomSlot',TFAR_defaultIntercomSlot]}; _intercom != 0";
					statement="(vehicle ACE_Player) setVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],0,true];";
				};
				class TFAR_IntercomChannel_Crew
				{
					displayName="Crew";
					condition="_vehicle = vehicle ACE_Player; _intercom = _vehicle getVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],-2]; if (_intercom == -2) then {_intercom = _vehicle getVariable ['TFAR_defaultIntercomSlot',TFAR_defaultIntercomSlot]}; _intercom != -1";
					statement="(vehicle ACE_Player) setVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],-1,true];";
				};
				class TFAR_IntercomChannel_Command
				{
					displayName="Command";
					condition="_vehicle = vehicle ACE_Player; _intercom = _vehicle getVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],-2]; if (_intercom == -2) then {_intercom = _vehicle getVariable ['TFAR_defaultIntercomSlot',TFAR_defaultIntercomSlot]}; _intercom != 1";
					statement="(vehicle ACE_Player) setVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],1,true];";
				};
				class TFAR_IntercomChannel_Passengers
				{
					displayName="Passengers";
					condition="_vehicle = vehicle ACE_Player; _intercom = _vehicle getVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],-2]; if (_intercom == -2) then {_intercom = _vehicle getVariable ['TFAR_defaultIntercomSlot',TFAR_defaultIntercomSlot]}; _intercom != 2";
					statement="(vehicle ACE_Player) setVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],2,true];";
				};
				class TFAR_IntercomChannel_Misc
				{
					displayName="Misc";
					condition="_vehicle = vehicle ACE_Player; _intercom = _vehicle getVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],-2]; if (_intercom == -2) then {_intercom = _vehicle getVariable ['TFAR_defaultIntercomSlot',TFAR_defaultIntercomSlot]}; _intercom != 3";
					statement="(vehicle ACE_Player) setVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],3,true];";
				};
				class TFAR_IntercomChannel_SeraphsSearchHistory
				{
					displayName="Seraph's Search History";
					condition="_vehicle = vehicle ACE_Player; _intercom = _vehicle getVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],-2]; if (_intercom == -2) then {_intercom = _vehicle getVariable ['TFAR_defaultIntercomSlot',TFAR_defaultIntercomSlot]}; _intercom != 4";
					statement="(vehicle ACE_Player) setVariable [format ['TFAR_IntercomSlot_%1',(netID ACE_Player)],4,true];";
				};
			};
		};
		class RenderTargets
		{
			class commander_display
			{
				renderTarget="rendertarget0";
				class CameraView1
				{
					pointPosition="commanderview";
					pointDirection="commanderview_dir";
					renderVisionMode=0;
					renderQuality=2;
					fov=0.305731;
					turret[]={1};
				};
				BBoxes[]=
				{
					"PIP_COM_TL",
					"PIP_COM_TR",
					"PIP_COM_BL",
					"PIP_COM_BR"
				};
			};
		};
		soundLocked[]=
		{
			"\A3\Sounds_F\weapons\Rockets\opfor_lock_1",
			1,
			1
		};
		soundIncommingMissile[]=
		{
			"\A3\Sounds_F\vehicles\air\noises\alarm_locked_by_missile_1",
			0.31622776,
			1
		};
		smokeLauncherGrenadeCount=12;
		smokeLauncherVelocity=25;
		smokeLauncherOnTurret=0;
		smokeLauncherAngle=150;
		class CargoTurret_BaseTurret: CargoTurret
		{
			gunnerAction = "passenger_inside_1";
			gunnerInAction = "passenger_inside_1";
			proxyType = "CPCargo";
			gunnerCompartments = "Compartment2";
			memoryPointsGetInGunner = "pos driver";
			memoryPointsGetInGunnerDir = "pos driver dir";
			soundAttenuationTurret = "HeliAttenuationGunner";
			isPersonTurret = 1;
			showAsCargo = 1;
			hasGunner = 1;
			ejectDeadGunner = 1;
			canHideGunner = 0;
			gunnerGetInAction = "GetInHeli_Light_01bench";
			gunnerGetOutAction = "GetOutLow";
			inGunnerMayFire = 1;
			outGunnerMayFire = 1;
			minTurn = -90;
			maxTurn = 90;
			initTurn = 0;
			minElev = -35;
			maxElev = 55;
			initElev = 0;
			minOutTurn = -90;
			maxOutTurn = 90;
			initOutTurn = 0;
			minOutElev = -35;
			maxOutElev = 55;
			initOutElev = 0;
		};
		class Turrets: Turrets
		{
			// Primary gunner uses the dual-cannon parent axes and matching paired muzzle points.
			class MainTurret: MainTurret
			{
				startEngine = 0;
				hideWeaponsGunner = 1;
				showCrewAim = 2;
				stabilizedInAxes = 3;
				gunBeg[] = {"LeftGunnerTurret_Muzzle","RightGunnerTurret_Muzzle"};
				gunEnd[] = {"LeftGunnerTurret_Muzzle_Dir","RightGunnerTurret_Muzzle_Dir"};
				memoryPointGun[] = {"LeftGunnerTurret_Muzzle","RightGunnerTurret_Muzzle"};
				memoryPointGunDir[] = {"LeftGunnerTurret_Muzzle_Dir","RightGunnerTurret_Muzzle_Dir"};
				weapons[] = {"FST_VW_Sabre_30mm_Cannon","FST_VW_Sabre_30mm_AP_Cannon","FST_VW_Sabre_LG_MissileLauncher"};
				magazines[] = {"FST_VW_120Rnd_30mm_HE_Bolts","FST_VW_120Rnd_30mm_HE_Bolts","FST_VW_120Rnd_30mm_HE_Bolts","FST_VW_120Rnd_30mm_HE_Bolts","FST_VW_120Rnd_30mm_HE_Bolts","FST_VW_120Rnd_30mm_HE_Bolts","FST_VW_120Rnd_30mm_AP_Bolts","FST_VW_120Rnd_30mm_AP_Bolts","FST_VW_120Rnd_30mm_AP_Bolts","FST_VW_4Rnd_SabreAPC_LG_Missiles"}; // AP cannon + 3 AP mags: Miran 18 Oct, Raiders could not kill AATs
				turretInfoType = "RscWeaponRangeZeroing";
				discreteDistance[] = {100,200,300,400,500,600,700,800,900,1000,1100,1200,1300,1400,1500,1600,1700,1800,1900,2000};
				selectionFireAnim = "zasleh2";
				flash = "gunfire";
				animationSourceBody = "LeftMainGun_Yaw";
				animationSourceGun = "LeftMainGun_Pitch";
				body = "LeftMainGun_Yaw";
				gun = "LeftMainGun_Pitch";
				soundServo[] = {"A3\Sounds_F\vehicles\armor\noises\servo_best",0.01,1,50};
				discreteDistanceInitIndex = 2;
				memoryPointGunnerOptics = "gunnerview";
				gunnerOpticsEffect[] = {};
				gunnerForceOptics = 1;
				visionMode[] = {"Normal","NVG", "TI"};
				thermalMode[] = {};
				missileBeg = "LeftGunnerTurret_Muzzle_Dir";
				missileEnd = "LeftGunnerTurret_Muzzle";
				rocketBeg = "LeftGunnerTurret_Muzzle";
				rocketEnd = "LeftGunnerTurret_Muzzle_Dir";
				gunnerOpticsShowCursor = 1;
				gunnerInOpticsShowCursor = 1;
				usepip = 2;
				gunnerOpticsModel = "\A3\weapons_f\reticle\Optics_Commander_02_F";
				gunnerOutOpticsModel = "\A3\weapons_f\reticle\Optics_Commander_02_F";
				class OpticsIn: Optics_Gunner_APC_01
				{
					class Wide: Wide{};
					class Medium: Medium{};
					class Narrow: Narrow{};
				};
				gunnerAction = "Saber_Driver";
				forceHideGunner = 1;
				outGunnerMayFire = 0;
				gunnerInAction = "Saber_Driver";
				gunnerRightHandAnimName = "";
				gunnerLeftHandAnimName = "";
				gunnerFireAlsoInInternalCamera = 1;
				gunnerOutFireAlsoInInternalCamera = 1;
				proxyIndex = 2;
				viewGunnerInExternal = 1;
				proxytype = "CPGunner";
				gunnername = "Gunner";
				commanding = 1;
				personTurretAction = "vehicle_turnout_1";
				minOutElev = -10;
				maxOutElev = 15;
				initOutElev = 0;
				minOutTurn = -90;
				maxOutTurn = 90;
				initOutTurn = 0;
				minTurn = -15;
				maxTurn = 15;
				initTurn = 0;
				minElev = -8;
				maxElev = 20;
				initElev = 0;
				inGunnerMayFire = 1;
				LODTurnedOut = 1000;
				LODTurnedIn = 1000;
				gunnerGetInAction = "GetInHigh";
				gunnerGetOutAction = "GetOutHigh";
				gunnerOutOpticsShowCursor = 1;
				maxHorizontalRotSpeed = 0.720001;
				class HitPoints
				{
					class HitCommanderTurret
					{
						isTurret = 1;
						armor = 1.2;
						material = -1;
						name = "vez";
						visual = "vez";
						passThrough = 0;
						minimalHit = 0.02;
						explosionShielding = 0.3;
						radius = 0.25;
					};
					class HitCommanderGun
					{
						isGun = 1;
						armor = 1.2;
						material = -1;
						name = "zbran";
						visual = "";
						passThrough = 0;
						minimalHit = 0;
						explosionShielding = 1;
						radius = 0.25;
					};
				};
				class ViewOptics: RCWSOptics
				{
					visionMode[] = {"Normal","TI"};
				};
				class Components: Components
				{
					class VehicleSystemsDisplayManagerComponentLeft: VehicleSystemsTemplateLeftGunner
					{
						class Components: components
						{
							class SensorDisplay
							{
								componentType = "SensorsDisplayComponent";
								range[] = {800,400,200,1600};
								resource = "RscCustomInfoSensors";
							};
						};
					};
					class VehicleSystemsDisplayManagerComponentRight: VehicleSystemsTemplateRightGunner
					{
						defaultDisplay = "SensorDisplay";
						class Components: components
						{
							class SensorDisplay
							{
								componentType = "SensorsDisplayComponent";
								range[] = {800,400,200,1600};
								resource = "RscCustomInfoSensors";
							};
						};
					};
				};
				class Turrets{};
			};
			// Commander station controls the roof MG and observation systems independently of the main gunner.
			class CommanderTurret: MainTurret
			{
				primaryObserver = 1;
				startEngine = 0;
				hideWeaponsGunner = 0;
				showCrewAim = 2;
				stabilizedInAxes = 3;
				memoryPointGun[] = {"CommanderMuzzle"};
				weapons[] = {"FST_VW_Sabre_Commander_MG"};
				magazines[] = {"3AS_300Rnd_SabreMG_Mag","3AS_300Rnd_SabreMG_Mag","3AS_300Rnd_SabreMG_Mag","3AS_300Rnd_SabreMG_Mag","3AS_300Rnd_SabreMG_Mag","3AS_300Rnd_SabreMG_Mag"};
				turretInfoType = "RscWeaponRangeZeroing";
				discreteDistance[] = {100,200,300,400,500,600,700,800,900,1000,1100,1200,1300,1400,1500};
				selectionFireAnim = "zasleh2";
				flash = "gunfire";
				animationSourceBody = "CommanderTurret";
				animationSourceGun = "Yaw_CommanderTurret";
				body = "CommanderTurret";
				gun = "Yaw_CommanderTurret";
				soundServo[] = {"A3\Sounds_F\vehicles\armor\noises\servo_best",0.01,1,50};
				discreteDistanceInitIndex = 2;
				memoryPointGunnerOptics = "commanderview";
				memoryPointGunnerOutOptics = "commanderview";
				gunnerOpticsEffect[] = {};
				gunnerForceOptics = 0;
				visionMode[] = {"Normal"};
				thermalMode[] = {};
				gunnerInOpticsShowCursor = 1;
				usepip = 2;
				gunnerOpticsModel = "\A3\weapons_f\reticle\Optics_Commander_02_F";
				gunnerOutOpticsModel = "\A3\weapons_f\reticle\Optics_Commander_02_F";
				gunnerOutForceOptics = 0;
				gunnerOutOpticsShowCursor = 1;
				class OpticsIn: Optics_Gunner_APC_01
				{
					class Wide: Wide{};
					class Medium: Medium{};
					class Narrow: Narrow{};
				};
				gunnerAction = "Commander_MBT_01_cannon_F_out";
				forceHideGunner = 0;
				canHideGunner = 1;
				outGunnerMayFire = 1;
				gunnerInAction = "Saber_Commander_In";
				gunnerOutAction = "Commander_MBT_01_cannon_F_out";
				gunnerRightHandAnimName = "";
				gunnerLeftHandAnimName = "";
				gunnerFireAlsoInInternalCamera = 1;
				gunnerOutFireAlsoInInternalCamera = 1;
				proxyIndex = 3;
				viewGunnerInExternal = 1;
				proxytype = "CPCommander";
				gunnername = "Commander";
				commanding = 2;
				personTurretAction = "vehicle_turnout_1";
				minOutElev = -10;
				maxOutElev = 25;
				initOutElev = 0;
				minOutTurn = -135;
				maxOutTurn = 135;
				initOutTurn = 0;
				minTurn = -90;
				maxTurn = 90;
				initTurn = 0;
				minElev = -8;
				maxElev = 20;
				initElev = 0;
				inGunnerMayFire = 0;
				LODTurnedOut = 1000;
				LODTurnedIn = 1000;
				gunnerGetInAction = "GetInHigh";
				gunnerGetOutAction = "GetOutHigh";
				class HitPoints
				{
					class HitTurret
					{
						armor = 1.2;
						material = -1;
						name = "vez";
						visual = "vez";
						passThrough = 0;
						minimalHit = 0.02;
						explosionShielding = 0.3;
						radius = 0.25;
					};
					class HitGun
					{
						armor = 1.2;
						material = -1;
						name = "zbran";
						visual = "";
						passThrough = 0;
						minimalHit = 0;
						explosionShielding = 1;
						radius = 0.25;
					};
				};
				class ViewOptics: RCWSOptics
				{
					visionMode[] = {"Normal","TI"};
				};
				class Components: Components
				{
					class VehicleSystemsDisplayManagerComponentLeft: VehicleSystemsTemplateLeftGunner
					{
						class Components: components
						{
							class SensorDisplay
							{
								componentType = "SensorsDisplayComponent";
								range[] = {800,400,200,1600};
								resource = "RscCustomInfoSensors";
							};
						};
					};
					class VehicleSystemsDisplayManagerComponentRight: VehicleSystemsTemplateRightGunner
					{
						defaultDisplay = "SensorDisplay";
						class Components: components
						{
							class SensorDisplay
							{
								componentType = "SensorsDisplayComponent";
								range[] = {800,400,200,1600};
								resource = "RscCustomInfoSensors";
							};
						};
					};
				};
				class Turrets{};
			};
			// Exterior turret seats (proxies 10-22): passengers can fire
			// Upper Left Exterior seats (proxy 10-13): left side entry
			class CargoTurret_10: CargoTurret_BaseTurret
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_10";
				proxyIndex = 10;
				playerPosition = 2;
				getInRadius = 5;
				memoryPointsGetInGunner = "leftsideentry";
				memoryPointsGetInGunnerDir = "leftsideentry_dir";
				inGunnerMayFire = 1;
				outGunnerMayFire = 1;
				personTurretAction = "vehicle_turnout_2";
				minTurn = -85;
				maxTurn = 85;
				minOutTurn = -85;
				maxOutTurn = 85;
			};
			class CargoTurret_11: CargoTurret_10
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_11";
				proxyIndex = 11;
				playerPosition = 3;
			};
			class CargoTurret_12: CargoTurret_10
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_12";
				proxyIndex = 12;
				playerPosition = 4;
			};
			class CargoTurret_13: CargoTurret_10
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_13";
				proxyIndex = 13;
				playerPosition = 5;
			};
			// Lower Left Exterior seats (proxy 14-15): left side entry
			class CargoTurret_14: CargoTurret_10
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_14";
				proxyIndex = 14;
				playerPosition = 6;
			};
			class CargoTurret_15: CargoTurret_10
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_15";
				proxyIndex = 15;
				playerPosition = 7;
			};
			// Upper Right Exterior seats (proxy 16-19): right side entry
			class CargoTurret_16: CargoTurret_BaseTurret
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_16";
				proxyIndex = 16;
				playerPosition = 8;
				getInRadius = 5;
				memoryPointsGetInGunner = "rightsideentry";
				memoryPointsGetInGunnerDir = "rightsideentry_dir";
				inGunnerMayFire = 1;
				outGunnerMayFire = 1;
				personTurretAction = "vehicle_turnout_2";
				minTurn = -85;
				maxTurn = 85;
				minOutTurn = -85;
				maxOutTurn = 85;
			};
			class CargoTurret_17: CargoTurret_16
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_17";
				proxyIndex = 17;
				playerPosition = 9;
			};
			class CargoTurret_18: CargoTurret_16
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_18";
				proxyIndex = 18;
				playerPosition = 10;
			};
			class CargoTurret_19: CargoTurret_16
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_19";
				proxyIndex = 19;
				playerPosition = 11;
			};
			// Rear external passenger seat (proxy 20)
			class CargoTurret_20: CargoTurret_BaseTurret
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_20";
				proxyIndex = 20;
				playerPosition = 12;
				memoryPointsGetInGunner = "pos driver";
				memoryPointsGetInGunnerDir = "pos driver dir";
				inGunnerMayFire = 1;
				outGunnerMayFire = 1;
				personTurretAction = "vehicle_turnout_2";
				minTurn = -85;
				maxTurn = 85;
				minOutTurn = -85;
				maxOutTurn = 85;
				minOutElev = -35;
				maxOutElev = 55;
				// Rear exterior -- passengers use personal weapons (isPersonTurret)
			};
			// Lower Right Exterior seats (proxy 21-22): right side entry
			class CargoTurret_21: CargoTurret_BaseTurret
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_21";
				proxyIndex = 21;
				playerPosition = 13;
				getInRadius = 5;
				memoryPointsGetInGunner = "rightsideentry";
				memoryPointsGetInGunnerDir = "rightsideentry_dir";
				inGunnerMayFire = 1;
				outGunnerMayFire = 1;
				personTurretAction = "vehicle_turnout_2";
				minTurn = -85;
				maxTurn = 85;
				minOutTurn = -85;
				maxOutTurn = 85;
			};
			class CargoTurret_22: CargoTurret_21
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_22";
				proxyIndex = 22;
				playerPosition = 14;
			};
			// Named internal passenger seat (proxy 23). CargoTurret_BaseTurret sets showAsCargo = 1.
			class CargoTurret_23: CargoTurret_BaseTurret
			{
				gunnerName = "$STR_FST_SABER_APC_GUNNER_SEAT_23";
				proxyIndex = 23;
				playerPosition = 15;
				isPersonTurret = 1;
				inGunnerMayFire = 0;
				outGunnerMayFire = 0;
				minTurn = -85;
				maxTurn = 85;
				minOutTurn = -85;
				maxOutTurn = 85;
			};
		};
		class Damage
		{
			tex[]={};
			mat[]=
			{
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo1.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo2.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo3.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo4.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo5.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo6.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo7.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo8.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo9.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo10.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo11.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_damage.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Emissive.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Emissive.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Emissive_Gun.rvmat",
				"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Emissive_Gun.rvmat",
				"A3\armor_f_gamma\MBT_01\Data\MBT_01_body_destruct.rvmat"
			};
		};
		// Connect model.cfg animations to weapon reload and hitpoint damage sources.
		class AnimationSources: AnimationSources
		{
			class muzzle_rot_cannon
			{
				source="ammorandom";
				weapon="cannon_120mm";
			};
			class muzzle_rot_coax
			{
				source="ammorandom";
				weapon="LMG_M200";
			};
			class muzzle_hide_coax
			{
				source="reload";
				weapon="LMG_M200";
			};
			class recoil_source
			{
				source="reload";
				weapon="FST_VW_Sabre_30mm_Cannon";
			};
			class LeftMainGun_Recoil_source
			{
				source="reload";
				weapon="FST_VW_Sabre_30mm_Cannon";
			};
			class RightMainGun_Recoil_source
			{
				source="reload";
				weapon="FST_VW_Sabre_30mm_Cannon";
			};
			class Smoke_source
			{
				source="revolving";
				weapon="SmokeLauncher";
			};
			class HitEngine_src
			{
				source="Hit";
				hitpoint="HitEngine";
				raw=1;
			};
			class HitFuel_src
			{
				source="Hit";
				hitpoint="HitFuel";
				raw=1;
			};
			class HitFrontArmor_src
			{
				source="Hit";
				hitpoint="HitFrontArmor";
				raw=1;
			};
			class HitFrontArmorNOpen_src
			{
				source="Hit";
				hitpoint="HitFrontArmorNOpen";
				raw=1;
			};
			class HitLSideArmor_src
			{
				source="Hit";
				hitpoint="HitLSideArmor";
				raw=1;
			};
			class HitRSideArmor_src
			{
				source="Hit";
				hitpoint="HitRSideArmor";
				raw=1;
			};
			class HitRearDoor_src
			{
				source="Hit";
				hitpoint="HitRearDoor";
				raw=1;
			};
			class HitHull_src
			{
				source="Hit";
				hitpoint="HitHull";
				raw=1;
			};
			class HitLTrack_src
			{
				source="Hit";
				hitpoint="HitLTrack";
				raw=1;
			};
			class HitRTrack_src
			{
				source="Hit";
				hitpoint="HitRTrack";
				raw=1;
			};
			class HitMainGun_src
			{
				source="Hit";
				hitpoint="HitGun";
				raw=1;
			};
			class HitTurret_src
			{
				source="Hit";
				hitpoint="HitTurret";
				raw=1;
			};
		};
		class Library
		{
			libTextDesc="$STR_A3_CfgVehicles_MBT_01_cannon_base_F_Library0";
		};
		class TransportMagazines
		{
		};
		class TransportWeapons
		{
		};
		class TransportItems
		{
		};
	};
	class FST_Vehicle_Land_SabreAPC_base_F: FST_Vehicle_Land_Base
	{
		crew="B_crew_F";
		typicalCargo[]=
		{
			"B_Soldier_F"
		};
		side=1;
		faction="BLU_F";
	};
	class FST_Vehicle_Land_SabreAPC: FST_Vehicle_Land_SabreAPC_base_F
	{
		// Prevent explosive splash damage from transferring to occupants.
		crewExplosionProtection=1;
		// Lock and incoming-missile warnings (Miran 18 Oct, Sarrak-2: "Raiders arent getting a warning when HMPs with ATGMs lock onto them").
		// Nothing in the chain (FST_Vehicle_Land_Base -> Tank_F) set these, so the engine default 0 meant no warning. Vanilla tank values.
		LockDetectionSystem="1 + 2 + 4 + 8";
		incomingMissileDetectionSystem=16;
		ace_cargo_space=90;
		ace_cargo_hasCargo=1;
		differentialType="all_limited";
		frontRearSplit=0.5;
		frontBias=1.35;
		rearBias=1.35;
		centreBias=1.4;
		class EventHandlers: DefaultEventHandlers
		{
			// Initialize ammo/refuel state, hatch and pod animations, local lights, armor UI scripts, the scripted water hover, and driver strafing.
			fired="_this call (uiNamespace getVariable 'BIS_fnc_effectFired');";
			init="_this call FST_Raider_fnc_initSabre; [_this select 0] call FST_Raider_fnc_waterHover; [_this select 0] call FST_Raider_fnc_strafe;";
		};
		class SimpleObject
		{
			eden=1;
			animate[]=
			{
				{
					"damagehide",
					0
				},
			// Eden simple-object animation state; keeps editor previews aligned with the model's default pose.
				{
					"wheel_koll1",
					0
				},
				
				{
					"wheel_kolol1",
					0
				},
				
				{
					"wheel_podkolol1",
					0
				},
				
				{
					"wheel_kolp1",
					0
				},
				
				{
					"wheel_kolop1",
					0
				},
				
				{
					"wheel_podkolop1",
					0
				},
				
				{
					"wheel_koll2",
					0
				},
				
				{
					"wheel_kolp2",
					0
				},
				
				{
					"wheel_kolol2",
					0
				},
				
				{
					"wheel_kolol3",
					0
				},
				
				{
					"wheel_kolol4",
					0
				},
				
				{
					"wheel_kolol5",
					0
				},
				
				{
					"wheel_kolol6",
					0
				},
				
				{
					"wheel_kolop2",
					0
				},
				
				{
					"wheel_kolop3",
					0
				},
				
				{
					"wheel_kolop4",
					0
				},
				
				{
					"wheel_kolop5",
					0
				},
				
				{
					"wheel_kolop6",
					0
				},
				
				{
					"wheel_podkolol2",
					0
				},
				
				{
					"wheel_podkolol3",
					0
				},
				
				{
					"wheel_podkolol4",
					0
				},
				
				{
					"wheel_podkolol5",
					0
				},
				
				{
					"wheel_podkolol6",
					0
				},
				
				{
					"wheel_podkolop2",
					0
				},
				
				{
					"wheel_podkolop3",
					0
				},
				
				{
					"wheel_podkolop4",
					0
				},
				
				{
					"wheel_podkolop5",
					0
				},
				
				{
					"wheel_podkolop6",
					0
				},
				
				{
					"podkolol1_hide_damage",
					0
				},
				
				{
					"podkolol2_hide_damage",
					0
				},
				
				{
					"podkolol3_hide_damage",
					0
				},
				
				{
					"podkolol4_hide_damage",
					0
				},
				
				{
					"podkolol5_hide_damage",
					0
				},
				
				{
					"podkolol6_hide_damage",
					0
				},
				
				{
					"podkolol7_hide_damage",
					0
				},
				
				{
					"podkolol8_hide_damage",
					0
				},
				
				{
					"podkolop1_hide_damage",
					0
				},
				
				{
					"podkolop2_hide_damage",
					0
				},
				
				{
					"podkolop3_hide_damage",
					0
				},
				
				{
					"podkolop4_hide_damage",
					0
				},
				
				{
					"podkolop5_hide_damage",
					0
				},
				
				{
					"podkolop6_hide_damage",
					0
				},
				
				{
					"podkolop7_hide_damage",
					0
				},
				
				{
					"podkolop8_hide_damage",
					0
				},
				
				{
					"damagevez",
					0
				},
				
				{
					"mainturret",
					0
				},
				
				{
					"LeftMainGun",
					0
				},

				{
					"RightMainGun",
					0
				},

				{
					"LeftMainGun_Recoil",
					0
				},

				{
					"RightMainGun_Recoil",
					0
				},

				{
					"MissilePods",
					0
				},

				{
					"hatchcommander",
					0
				},
				
				{
					"recoil",
					0
				},
				
				{
					"obsturret",
					0
				},
				
				{
					"obsgun",
					0
				},
				
				{
					"maingunoptics",
					0.17
				},
				
				{
					"maingunint",
					0.17
				},
				
				{
					"damagevezvelitele",
					0
				},
				
				{
					"poklop_commander_damage",
					0
				},
				
				{
					"poklop_driver_damage",
					0
				},
				
				{
					"hatchdriver",
					0
				},
				
				{
					"plates_1_y",
					0
				},
				
				{
					"plates_2_y",
					0
				},
				
				{
					"plates_1_x",
					0
				},
				
				{
					"plates_2_x",
					0
				},
				
				{
					"plates_1_bank",
					0
				},
				
				{
					"plates_2_bank",
					0
				},
				
				{
					"drivingwheel",
					0
				},
				
				{
					"indicatorspeed_mfd_driver",
					0
				},
				
				{
					"indicatorrpm",
					0
				},
				
				{
					"indicatorrpm_mfd_driver",
					0
				},
				
				{
					"lights_driver",
					0
				},
				
				{
					"lights_driver_off",
					0
				},
				
				{
					"lights_turret",
					0
				},
				
				{
					"dmg_com_halo_unhide",
					0
				},
				
				{
					"engine_damage_indicator",
					0
				},
				
				{
					"main_gun_damage_indicator",
					0
				},
				
				{
					"track_damage_indicator",
					0
				},
				
				{
					"pedal_thrust",
					0
				},
				
				{
					"pedal_brake",
					0
				},
				
				{
					"indicatortempwater_mfd_driver",
					0
				},
				
				{
					"indicatorfuel_mfd_driver",
					1
				},
				
				{
					"indicator_hull_direction_mfd_driver",
					0
				},
				
				{
					"indicator_main_turret_mfd_driver",
					0
				},
				
				{
					"indicator_hull_direction_mfd_com",
					0
				},
				
				{
					"indicator_main_turret_mfd_com",
					0
				},
				
				{
					"indicator_main_turret_onscreen_com",
					0
				},
				
				{
					"indicator_com_turret_mfd_com",
					0
				},
				
				{
					"indicator_com_turret_onscreen_com",
					0
				},
				
				{
					"indicator_hull_direction_mfd_gunner",
					0
				},
				
				{
					"indicator_main_turret_mfd_gunner",
					0
				},
				
				{
					"indicator_com_smoke_1",
					1
				},
				
				{
					"indicator_com_smoke_2",
					1
				},
				
				{
					"indicator_damage_engine",
					0
				},
				
				{
					"indicator_damage_fuel",
					0
				},
				
				{
					"indicator_damage_tracks",
					0
				},
				
				{
					"indicator_turret_damage_hull",
					0
				},
				
				{
					"lights_turret2",
					0
				},
				
				{
					"indicator_turret_damage_engine",
					0
				},
				
				{
					"indicator_turret_damage_fuel",
					0
				},
				
				{
					"indicator_turret_damage_main_gun",
					0
				},
				
				{
					"indicator_turret_damage_track",
					0
				},
				
				{
					"indicator_turret_damage_turret",
					0
				},
				
				{
					"indicator_turret_damage_comturret",
					0
				},
				
				{
					"hide_mfd_and_pip_screen_driver",
					1
				},
				
				{
					"hide_mfd_and_pip_screen_gunner",
					1
				},
				
				{
					"hide_mfd_elements",
					1
				},
				
				{
					"cannon_muzzle_flash",
					0
				},
				
				{
					"zaslehrot_cannon",
					521
				},
				
				{
					"cannon_ready_light",
					0
				},
				
				{
					"turret_control_x",
					0
				},
				
				{
					"turret_control_y",
					0
				},
				
				{
					"com_turret_control_x",
					0
				},
				
				{
					"com_turret_control_y",
					0
				},
				
				{
					"indicator_com_turret_mfd_gunner",
					0
				},
				
				{
					"indicator_com_turret_mfd_driver",
					0
				}
			};
			hide[]=
			{
				"clan",
				"zasleh",
				"zasleh_1",
				"light_l",
				"light_r",
				"zadni svetlo",
				"brzdove svetlo",
				"podsvit pristroju",
				"poskozeni"
			};
			verticalOffset=2.477;
			verticalOffsetWorld=-0.20900001;
			postinit="[this, '', []] call bis_fnc_initVehicle";
		};
		editorPreview="FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Icons\FST_Vehicles_Land_APC_SabreAPC_EditorPreview.jpg";
		scope=2;
		displayName="$STR_FST_SABER_APC_DISPLAYNAME";
		hiddenSelections[]=
		{
			"Camo",
			"Camo1",
			"Camo2",
			"Camo3",
			"Camo4",
			"Camo5",
			"Camo6",
			"Camo7",
			"Camo8",
			"Camo9",
			"Camo10",
			"Camo11",
			"Emissive",
			"Emissive_Gun"
		};
		hiddenSelectionsTextures[]=
		{
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo1_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo2_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo3_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo4_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo5_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo6_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo7_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo8_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo9_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo10_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo11_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo1_co.paa",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo2_co.paa"

		};
		hiddenSelectionsMaterials[]=
		{
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo1.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo2.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo3.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo4.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo5.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo6.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo7.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo8.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo9.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo10.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Camo11.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Emissive.rvmat",
			"FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Data\Textures\Base\Emissive_Gun.rvmat"
		};
		class UserActions
		{
			class OpenRearDoor
			{
				displayName="$STR_FST_SABER_APC_ACTION_OPEN_REAR_DOOR";
				position="RearDoor";
				radius=4;
				priority=10;
				onlyForPlayer=0;
				condition="(alive this) && ( (this animationSourcePhase 'rear_door_rotate' < 0.5))";
				statement="this animateSource ['rear_door_rotate',1,false]";
			};
			class CloseRearDoor: OpenRearDoor
			{
				displayName="$STR_FST_SABER_APC_ACTION_CLOSE_REAR_DOOR";
				condition="(alive this) && ( (this animationSourcePhase 'rear_door_rotate' >= 0.5))";
				statement="this animateSource ['rear_door_rotate',0,false]";
			};
			class OpenMainHatch: OpenRearDoor
			{
				displayName="$STR_FST_SABER_APC_ACTION_OPEN_HATCH";
				position="MainHatch";
				condition="(alive this) && (this animationSourcePhase 'main_hatch_rotate' < 0.5)";
				statement="this animateSource ['main_hatch_rotate',1,false]";
			};
			class CloseMainHatch: OpenMainHatch
			{
				displayName="$STR_FST_SABER_APC_ACTION_CLOSE_HATCH";
				condition="(alive this) && (this animationSourcePhase 'main_hatch_rotate' >= 0.5)";
				statement="this animateSource ['main_hatch_rotate',0,false]";
			};
		};
		class AnimationSources: AnimationSources
		{
			// User-controlled model animations; MissilePods is driven by the active gunner weapon in init.
			class rear_door_rotate
			{
				source="user";
				animPeriod=3;
				initPhase=0;
			};
			class main_hatch_rotate
			{
				source="user";
				animPeriod=4;
				initPhase=0;
			};
			class MissilePods
			{
				source="user";
				animPeriod=0.2;
				initPhase=0;
			};
		};
	};
};

class CfgFunctions {class FST_Raider {tag="FST_Raider";class Runtime {file="FST\FST_Vehicles\FST_Vehicles_Land\FST_Vehicles_Land_APC\FST_Vehicles_Land_APC_SabreAPC\Functions";class initSabre {};class startSabreOwner {};class updateSabreOwner {};class waterHover {};class strafe {};class strafeKeys {postInit=1;};class laatCarryConfig {};class laatCarryCandidate {};class laatCarryInit {};class laatCarryServer {};class laatCarryTune {};};};};

// LAAT/C carry slots, matched to the LAAT by isKindOf in order. slots[] are model-space [x,y] offsets
// (left wing, right wing, centre); the height is computed from both bounding boxes and zAdjust[] fine-tunes it.
// Tune live with FST_Raider_fnc_laatCarryTune, which copies the replacement lines to the clipboard.
class CfgFST_LAATCarry
{
	// 3AS LAAT/C: 3AS_LAATC, 3AS_LAATC_Wampa and FST_LAATC.
	class 3AS_LAAT_Cargo_Base
	{
		slots[]={{-5.2,-0.5},{5.2,-0.5},{0,0.5}};
		zAdjust[]={0,0,0};
		names[]={"Left wing","Right wing","Centre"};
	};
	// Legion LAAT/C: ls_vehicle_laatc, lsd_heli_laatc.
	class ls_vehicle_laatc_base: 3AS_LAAT_Cargo_Base {};
};
// Adds the carry actions to every 3AS (incl. FST) and Legion LAAT/C variant; matched by class name, so neither mod is required.
class Extended_Init_EventHandlers
{
	class 3AS_LAAT_Cargo_Base
	{
		class FST_laatCarry
		{
			init="[_this select 0] call FST_Raider_fnc_laatCarryInit";
		};
	};
	class ls_vehicle_laatc_base
	{
		class FST_laatCarry
		{
			init="[_this select 0] call FST_Raider_fnc_laatCarryInit";
		};
	};
};
