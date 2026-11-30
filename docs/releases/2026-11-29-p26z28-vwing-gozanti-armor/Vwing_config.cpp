// [41st] V-Wing (Aux Updater, 28 Nov 2026). Miran's picks, typed 28 Nov: "Escort interceptor", "It should use our missiles", "Yes, 24",
// "Just 41st V-Wing", "Just turn the 3As Red 41st green and call it good", "Raise them now", "Spawner for pilots", "Keep 14 km".
// Air-to-air escort only: 41st MEC120 Interceptor Cannon (3,000) + 24 Stormfury + flares; no ground attack, no designator. 3AS model, sounds, sensors, HitPoints kept.
class CfgPatches
{
	class FST_Vwing
	{
		units[]=
		{
			"FST_Vwing"
		};
		weapons[]=
		{
			"FST_Vwing_Cannon"
		};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"3AS_Vwing",
			"3AS_VehicleWeapons",
			"FST_LAAT"
		};
		author="41st Kaid Company";
	};
};
// Gunfighter cannon (Miran 28 Nov: "We want it to be a really good gunfighter ... even if we need to make our own guns").
// vs the 3AS MEC120: the lead marker now works on fighters (3AS maxLeadSpeed 83 m/s = 300 km/h; Vultures fly ~950 km/h),
// faster and flatter bolts (1035 m/s, drag -0.0003 -> 1300 m/s, -0.0002: 0.87 s -> 0.67 s to 800 m), tighter cone, 3,000 rounds.
// Same damage per bolt (hit 300) as the 3AS gun.
class CfgAmmo
{
	class 3AS_Vwing_Medium_Energy_Shells;
	class FST_Vwing_Energy_Bolt: 3AS_Vwing_Medium_Energy_Shells
	{
		airFriction=-0.0002;
		typicalSpeed=1300;
	};
};
class CfgMagazines
{
	class 3as_Vwing_700Rnd_Medium_shells;
	class FST_Vwing_1000Rnd_Energy: 3as_Vwing_700Rnd_Medium_shells
	{
		displayName="[41st] Interceptor Energy";
		displayNameShort="IEnergy";
		displayNameMFDFormat="IEnergy";
		count=1000;
		initSpeed=1300;
		maxLeadSpeed=300;
		ammo="FST_Vwing_Energy_Bolt";
	};
};
class CfgWeapons
{
	class 3as_ARC_Light_Canon;
	class 3as_Vwing_Medium_Cannon: 3as_ARC_Light_Canon
	{
		class LowROF;
	};
	class FST_Vwing_Cannon: 3as_Vwing_Medium_Cannon
	{
		displayName="[41st] Blastech MEC120 Interceptor Cannon";
		magazines[]=
		{
			"FST_Vwing_1000Rnd_Energy"
		};
		class LowROF: LowROF
		{
			dispersion=0.0025;
		};
	};
};
class CfgVehicles
{
	class Plane_Fighter_03_base_F;
	class 3AS_Vwing_base: Plane_Fighter_03_base_F
	{
		class TextureSources;
	};
	class FST_Vwing: 3AS_Vwing_base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] V-Wing";
		faction="FST_Faction";
		editorSubcategory="FST_Air_Vehicle";
		side=1;
		crew="FST_Pilot_P1";
		typicalCargo[]=
		{
			"FST_Pilot_P1"
		};
		driverCanEject=1;
		// the 3AS base misspells this property (incommingmissliedetectionsystem), so the stock V-wing never gets it
		incomingMissileDetectionSystem=16;
		// "Raise them now": 3AS 1100 / 250 / 100
		maxSpeed=1250;
		acceleration=600;
		armor=200;
		// Turning (Miran 28 Nov "Tune turning now"). The 3AS V-wing turned worse than the CIS Vulture it hunts (pitch authority 0.15-0.67 vs the
		// Vulture's 0.8-1.4, lift peak 7.25 vs 10.5). Targets: out-pitch the Delta-7 / Z-95 at fighting speeds, roughly match the Vulture,
		// keep a high-speed fall-off so corner speed matters. Untested: set from the config tables, checked in the test flight.
		elevatorSensitivity=1.2;	// 3AS 1 (Delta-7 1.2, Vulture 1.3)
		aileronSensitivity=1.1;		// 3AS 0.8 (Delta-7 1.1)
		elevatorCoef[]={0.5,0.8,1,1.05,1.1,1.15,1.15,1.1,1.05,0.95,0.85,0.7,0.6,0.5,0.45,0.4};	// 3AS peak 0.665, 0.15 at top speed
		aileronCoef[]={0.6,0.95,1.05,1.1,1.15,1.1,1.1,1.05,1,0.95,0.9,0.85,0.8,0.8,0.75,0.7};		// 3AS x ~1.2
		envelope[]={0.23,1.15,2.9,5.6,6.7,7.6,8.05,8.35,8.35,8.05,7.25,6.3,5.5,4.25,3.9,3.35,3,2.55,2.05};	// 3AS x 1.15 (peak 7.25 -> 8.35)
		draconicForceYCoef=6;		// 3AS 3.25: less mushing, the flight path follows the nose (Delta-7/Z-95 5.5, Vulture 8.5)
		weapons[]=
		{
			"FST_Vwing_Cannon",
			"FST_Stormfury_AA_Missile",
			"CMFlareLauncher"
		};
		magazines[]=
		{
			"FST_Vwing_1000Rnd_Energy",
			"FST_Vwing_1000Rnd_Energy",
			"FST_Vwing_1000Rnd_Energy",
			"FST_Stormfury_12Rnd_AA_Missile",
			"FST_Stormfury_12Rnd_AA_Missile",
			"240Rnd_CMFlare_Chaff_Magazine",
			"240Rnd_CMFlare_Chaff_Magazine"
		};
		hiddenSelections[]=
		{
			"camo1",
			"camo4",
			"camo5"
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Vehicles\Vwing\Data\FST_Vwing_Main_co.paa",
			"41st_Vehicles\Vwing\Data\FST_Vwing_AstromechDroid_co.paa",
			"41st_Vehicles\Vwing\Data\FST_Vwing_Wings_co.paa"
		};
		class TextureSources: TextureSources
		{
			class FST_41st
			{
				displayName="41st";
				author="41st Kaid Company";
				textures[]=
				{
					"41st_Vehicles\Vwing\Data\FST_Vwing_Main_co.paa",
					"41st_Vehicles\Vwing\Data\FST_Vwing_AstromechDroid_co.paa",
					"41st_Vehicles\Vwing\Data\FST_Vwing_Wings_co.paa"
				};
				factions[]=
				{
					"FST_Faction"
				};
			};
		};
		textureList[]=
		{
			"FST_41st",
			1
		};
	};
};
